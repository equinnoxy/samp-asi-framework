/*
	Test of net/HookedRakClient.cpp and samp/samp_version.h against a real samp.dll (mapped without running it).
	Same file in samp-framework-c and samp-custom-models; sw-admin-panel has one without TestVersion.

	Build and run from the folder with src\ and tests\ in an x86 Native Tools Command Prompt:
	  cl /nologo /EHsc /std:c++17 /MTd /RTC1 /D_CRT_SECURE_NO_WARNINGS /Isrc /I"%DXSDK_DIR%Include" tests\rakclient_test.cpp ^
	     src\net\HookedRakClient.cpp src\net\BitStream.cpp /Fe:rakclient_test.exe
	  rakclient_test.exe "C:\path\to\samp.dll"
*/

#include <stdio.h>
#include "net/HookedRakClient.h"
#include "samp/samp_structs.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { printf("FAIL line %d  %s\n", __LINE__, #x); failures++; } } while (0)

static int g_received, g_sent, g_rpc, g_rpcId, g_freed, g_queue;
static unsigned char g_data[2][1] = { { 228 }, { 207 } };
static Packet g_packets[2];

bool OnReceivePacket(Packet *p) { g_received++; return p->data[0] != 228; }
bool OnSendPacket(unsigned char *data, int length) { g_sent++; if (length) data[0]++; return true; }
bool OnSendRpc(int rpcId, BitStream *) { g_rpc++; g_rpcId = rpcId; return true; }

// stand-ins for samp.dll's Receive / DeallocatePacket, which need a running RakPeer
static Packet *__fastcall FakeReceive(void *, void *) { return g_queue < 2 ? &g_packets[g_queue++] : nullptr; }
static void __fastcall FakeDeallocate(void *, void *, Packet *) { g_freed++; }

// The right version, and its offsets point at what they should: each object's creation in samp.dll stores the pointer there.
static void TestVersion(HMODULE samp)
{
	int version = SampVersionOf(samp);
	printf("SampVersion %d\n", version);
	CHECK(version != 0 && SampVersion() == version);
	CHECK(SampVersionOf(GetModuleHandleA(nullptr)) == 0);
	const IMAGE_NT_HEADERS *nt = (const IMAGE_NT_HEADERS *) ((BYTE *) samp + ((const IMAGE_DOS_HEADER *) samp)->e_lfanew);
	const DWORD pointers[] = { SAMP_INFO_OFFSET, SAMP_CHAT_INFO_OFFSET, SAMP_CHAT_INPUT_INFO_OFFSET, SAMP_KILL_INFO_OFFSET, SAMP_D3DDEVICE_OFFSET };
	for (DWORD offset : pointers)
	{
		DWORD address = (DWORD) samp + offset;
		int stores = 0;
		for (int s = 0; s < nt->FileHeader.NumberOfSections; s++)	// R1 has its code in a later section
		{
			const IMAGE_SECTION_HEADER &section = IMAGE_FIRST_SECTION(nt)[s];
			const BYTE *code = (const BYTE *) samp + section.VirtualAddress;
			for (DWORD i = 0; i + 5 < section.Misc.VirtualSize; i++)	// mov [address], eax
				stores += code[i] == 0xA3 && *(const DWORD *) (code + i + 1) == address;
		}
		CHECK(stores > 0);
	}
	const DWORD functions[] = { SAMP_FUNC_ADDTOCHATWND, SAMP_FUNC_ADDCLIENTCMD, SAMP_FUNC_DEATHLIST_ADD, SAMP_FUNC_RESTARTGAME };
	for (DWORD function : functions)
	{
		const BYTE *f = (const BYTE *) samp + function;
		CHECK(f[0] >= 0x51 && f[0] <= 0x6A || f[0] == 0x83 || f[0] == 0x8B || f[0] == 0x81);	// a prologue
		CHECK(f[-1] == 0xCC || f[-1] == 0x90 || f[-1] == 0xC3 || f[-3] == 0xC2);					// after padding or a ret
	}
	// versioned fields: written and read back at the offset of this version, only there
	static BYTE pool[0x3000];
	stPlayerPool *players = (stPlayerPool *) pool;
	players->sLocalPlayerID = 0x1234;
	CHECK(players->sLocalPlayerID == 0x1234);
	static const DWORD id[] = { 0x4, 0x2F1C, 0x4, 0x0 }, listed[] = { 0xFDE, 0xFB4, 0x2A, 0xFD6 };
	CHECK(*(WORD *) (pool + id[version - 1]) == 0x1234);
	players->iIsListed[3] = 1;
	CHECK(*(int *) (pool + listed[version - 1] + 12) == 1);
}

int main(int argc, char **argv)
{
	setvbuf(stdout, nullptr, _IONBF, 0);
	SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
	HMODULE samp = argc > 1 ? LoadLibraryExA(argv[1], nullptr, DONT_RESOLVE_DLL_REFERENCES) : nullptr;
	if (!samp)
	{
		printf("usage: rakclient_test.exe <path to samp.dll>\n");
		return 2;
	}

	TestVersion(samp);
	void **vt = FindRakClientVTable(samp);
	CHECK(vt != nullptr);
	if (!vt)
		return 1;
	printf("RakClient vtable samp.dll+0x%X\n", (unsigned) ((DWORD) vt - (DWORD) samp));
	CHECK(!FindRakClientVTable(GetModuleHandleA(nullptr)));

	DWORD old;
	VirtualProtect(vt, 0x100, PAGE_EXECUTE_READWRITE, &old);
	vt[8] = (void *) FakeReceive;
	vt[9] = (void *) FakeDeallocate;
	void *before[4] = { vt[6], vt[7], vt[8], vt[25] };

	// A zeroed RakClient: samp.dll's real Send / RPC see "not connected" and return false.
	static unsigned char object[0x4000];
	void **field = (void **) (object + 0xDDE);	// where CNetGame::pRakClientInterface points
	*field = vt;
	RakClientInterface *volatile rak = (RakClientInterface *) field;

	CHECK(InstallRakClientHook(samp));
	CHECK(*field == vt);						// the object keeps its vtable pointer
	static const int sendSlots[] = { 6, 25 };
	for (int slot : sendSlots)					// the entries are plain functions, not jumps
	{
		const unsigned char *entry = (const unsigned char *) vt[slot];
		CHECK(entry[0] != 0x68);
#ifndef _DEBUG
		CHECK(entry[0] != 0xE9);				// debug builds go through the linker's jump table
#endif
	}

	BitStream bs;
	bs.Write((unsigned char) 206);
	CHECK(!rak->Send(&bs, HIGH_PRIORITY, RELIABLE, 0));
	CHECK(g_sent == 1 && bs.GetData()[0] == 207);	// edited in place
	char raw[1] = { 1 };
	CHECK(!rak->Send(raw, 1, HIGH_PRIORITY, RELIABLE, 0));
	CHECK(g_sent == 2 && raw[0] == 2);
	int id = 50;
	CHECK(!rak->RPC(&id, &bs, HIGH_PRIORITY, RELIABLE, 0, false));
	CHECK(g_rpc == 1 && g_rpcId == 50);

	g_packets[0].data = g_data[0];
	g_packets[1].data = g_data[1];
	g_packets[0].length = g_packets[1].length = 1;
	CHECK(rak->Receive() == &g_packets[1]);			// 228 dropped, the next packet returned
	CHECK(g_received == 2 && g_freed == 1);
	CHECK(rak->Receive() == nullptr);

	RemoveRakClientHook();
	CHECK(vt[6] == before[0] && vt[7] == before[1] && vt[8] == before[2] && vt[25] == before[3]);

	// Another mod hooked after us: its slot must survive our unload.
	CHECK(InstallRakClientHook(samp));
	vt[6] = (void *) FakeReceive;
	RemoveRakClientHook();
	CHECK(vt[6] == (void *) FakeReceive && vt[7] == before[1]);

	printf(failures ? "%d check(s) FAILED\n" : "all checks passed\n", failures);
	return failures ? 1 : 0;
}
