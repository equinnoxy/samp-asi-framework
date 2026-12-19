/*
	RakClient vtable hook (see HookedRakClient.h).
*/

#include "HookedRakClient.h"
#include <string.h>

// MSVC lays out overloads in reverse order of declaration: the BitStream versions of Send and RPC come
// first. Checked in samp.dll 0.3.7-R1, 0.3.7-R5 and 0.3.DL-R1 by the stack bytes each function pops.
enum { VT_SEND_BS = 6, VT_SEND_DATA = 7, VT_RECEIVE = 8, VT_RPC_BS = 25 };

typedef bool(__thiscall *SendBs_t)(void *self, BitStream *bs, PacketPriority priority, PacketReliability reliability, char channel);
typedef bool(__thiscall *SendData_t)(void *self, const char *data, int length, PacketPriority priority, PacketReliability reliability, char channel);
typedef Packet *(__thiscall *Receive_t)(void *self);
typedef bool(__thiscall *RpcBs_t)(void *self, int *rpcId, BitStream *bs, PacketPriority priority, PacketReliability reliability, char channel, bool timestamp);

static void **g_vt = nullptr;
static SendBs_t Orig_SendBs;
static SendData_t Orig_SendData;
static Receive_t Orig_Receive;
static RpcBs_t Orig_RpcBs;

// __fastcall with a dummy edx receives a __thiscall call
static bool __fastcall Hooked_SendBs(void *self, void *, BitStream *bs, PacketPriority priority, PacketReliability reliability, char channel)
{
	if (bs && !OnSendPacket(bs->GetData(), bs->GetNumberOfBytesUsed()))
		return false;
	return Orig_SendBs(self, bs, priority, reliability, channel);
}

static bool __fastcall Hooked_SendData(void *self, void *, const char *data, int length, PacketPriority priority, PacketReliability reliability, char channel)
{
	if (data && !OnSendPacket((unsigned char *) data, length))
		return false;
	return Orig_SendData(self, data, length, priority, reliability, channel);
}

static Packet *__fastcall Hooked_Receive(void *self, void *)
{
	Packet *p = Orig_Receive(self);
	while (p && !OnReceivePacket(p))
	{
		// nullptr means "queue empty" to SA:MP: after a dropped packet return the next one
		((RakClientInterface *) self)->DeallocatePacket(p);
		p = Orig_Receive(self);
	}
	return p;
}

static bool __fastcall Hooked_RpcBs(void *self, void *, int *rpcId, BitStream *bs, PacketPriority priority, PacketReliability reliability, char channel, bool timestamp)
{
	if (rpcId && !OnSendRpc(*rpcId, bs))
		return false;
	return Orig_RpcBs(self, rpcId, bs, priority, reliability, channel, timestamp);
}

static const struct { int slot; void *hook; void **orig; } HOOKS[] = {
	{ VT_SEND_BS, (void *) Hooked_SendBs, (void **) &Orig_SendBs },
	{ VT_SEND_DATA, (void *) Hooked_SendData, (void **) &Orig_SendData },
	{ VT_RECEIVE, (void *) Hooked_Receive, (void **) &Orig_Receive },
	{ VT_RPC_BS, (void *) Hooked_RpcBs, (void **) &Orig_RpcBs },
};

// RakClient derives from RakPeer and, at +0xDDE, from RakClientInterface. Its constructor stores the
// interface vtable with "mov [reg+0DDEh], imm32", and the destructor in slot 0 starts with "sub ecx, 0DDEh".
// That identifies the vtable in every samp.dll build without an offset table.
void **FindRakClientVTable(HMODULE samp)
{
	if (!samp)
		return nullptr;
	const unsigned char *base = (const unsigned char *) samp;
	const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *) (base + ((const IMAGE_DOS_HEADER *) base)->e_lfanew);
	const IMAGE_SECTION_HEADER *text = IMAGE_FIRST_SECTION(nt);
	const DWORD begin = (DWORD) base, end = begin + nt->OptionalHeader.SizeOfImage;
	const unsigned char *p = base + text->VirtualAddress, *last = p + text->Misc.VirtualSize - 10;
	for (; p <= last; p++)
	{
		if (p[0] != 0xC7 || (p[1] & 0xF8) != 0x80 || memcmp(p + 2, "\xDE\x0D\x00\x00", 4) != 0)
			continue;
		const DWORD vt = *(const DWORD *) (p + 6);
		if (vt < begin || vt > end - 4 * (VT_RPC_BS + 1))
			continue;
		const DWORD dtor = *(const DWORD *) vt;
		if (dtor >= begin && dtor <= end - 6 && memcmp((const void *) dtor, "\x81\xE9\xDE\x0D\x00\x00", 6) == 0)
			return (void **) vt;
	}
	return nullptr;
}

// One aligned pointer write: atomic for the game thread, which may be inside RakClient right now.
static void SwapSlots(bool install)
{
	DWORD old;
	if (!VirtualProtect(g_vt, (VT_RPC_BS + 1) * sizeof(void *), PAGE_EXECUTE_READWRITE, &old))
	{
		if (install)
			g_vt = nullptr;
		return;
	}
	for (const auto &h : HOOKS)
	{
		if (install)
		{
			*h.orig = g_vt[h.slot];		// before the slot goes live; may be another plugin's hook, it stays in the chain
			InterlockedExchangePointer(&g_vt[h.slot], h.hook);
		}
		else	// only undo our own entry: a mod that hooked after us keeps its chain
			InterlockedCompareExchangePointer(&g_vt[h.slot], *h.orig, h.hook);
	}
	VirtualProtect(g_vt, (VT_RPC_BS + 1) * sizeof(void *), old, &old);
}

bool InstallRakClientHook(HMODULE samp)
{
	if (g_vt)
		return true;
	g_vt = FindRakClientVTable(samp);
	if (g_vt)
		SwapSlots(true);
	return g_vt != nullptr;
}

void RemoveRakClientHook()
{
	if (g_vt)
		SwapSlots(false);
	g_vt = nullptr;
}
