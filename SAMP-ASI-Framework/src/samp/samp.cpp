/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#include <stdio.h>
#include "samp.h"
#include "net/HookedRakClient.h"

void SAMPFramework::addMessageToChat(D3DCOLOR cColor, const char *szMsg, ...)
{
	if (g_Chat == nullptr)
		return;

	void(__thiscall *AddToChatWindowBuffer) (const void *_this, int iType, const char *szText, const char *szPrefix, DWORD cColor, DWORD cPrefixColor) =
		(void(__thiscall *) (const void *, int, const char *, const char *, DWORD, DWORD)) (dwSAMPAddr + SAMP_FUNC_ADDTOCHATWND);

	if (szMsg == NULL)
		return;

	va_list ap;
	char tmp[512];
	memset(tmp, 0, 512);
	va_start(ap, szMsg);
	vsnprintf(tmp, sizeof(tmp) - 1, szMsg, ap);
	va_end(ap);

	return AddToChatWindowBuffer((void *) g_Chat, 8, tmp, NULL, cColor, 0x00);
}

void SAMPFramework::addClientCommand(const char *szCmd, CMDPROC pFunc)
{
	if (g_Input == nullptr)
		return;

	void(__thiscall *AddClientCommand) (const void *_this, const char *szCommand, CMDPROC pFunc) =
		(void(__thiscall *) (const void *, const char *, CMDPROC)) (dwSAMPAddr + SAMP_FUNC_ADDCLIENTCMD);

	if (szCmd == NULL)
		return;

	return AddClientCommand(g_Input, szCmd, pFunc);
}

void SAMPFramework::sendPacket(BitStream *bsParams)
{
	g_RakClient->Send(bsParams, HIGH_PRIORITY, UNRELIABLE_SEQUENCED, 0);
}

void SAMPFramework::sendRPC(int rpcId, BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp)
{
	g_RakClient->RPC(&rpcId, bitStream, priority, reliability, orderingChannel, shiftTimestamp);
}

void SAMPFramework::restartGame()
{
	if (g_SAMP == nullptr)
		return;

	((void(__thiscall *) (stSAMP *)) (dwSAMPAddr + SAMP_FUNC_RESTARTGAME))(g_SAMP);
}

bool SAMPFramework::tryInit(void)
{
	if (dwSAMPAddr == 0)
		dwSAMPAddr = (DWORD) GetModuleHandleA("samp.dll");

	if (dwSAMPAddr == 0)
		return false;

	g_SAMP = *(stSAMP **) (dwSAMPAddr + SAMP_INFO_OFFSET);

	if (g_SAMP == nullptr || g_SAMP->pPools == nullptr)
		return false;

	g_Chat = *(stChatInfo **) (dwSAMPAddr + SAMP_CHAT_INFO_OFFSET);

	if (g_Chat == nullptr)
		return false;

	g_Input = *(stInputInfo **) (dwSAMPAddr + SAMP_CHAT_INPUT_INFO_OFFSET);

	if (g_Input == nullptr)
		return false;

	if (g_SAMP->pRakClientInterface == nullptr)
		return false;

	g_RakClient = (RakClientInterface *) g_SAMP->pRakClientInterface;
	// Restored by shutdown() on unload.
	g_HookedRakClient = new HookedRakClientInterface();
	g_SAMP->pRakClientInterface = g_HookedRakClient;

	g_Vehicles = g_SAMP->pPools->pVehicle;
	g_Players = g_SAMP->pPools->pPlayer;

	isInited = true;

	return true;
}

// Puts samp.dll's own RakClient back and frees the wrapper. Only for an explicit unload (FreeLibrary):
// a call already running inside HookedRakClientInterface at that moment is not waited for.
void SAMPFramework::shutdown(void)
{
	if (!isInited)
		return;

	isInited = false;

	// Only undo our own patch; leave the slot alone if something else replaced it since.
	if (g_SAMP->pRakClientInterface == g_HookedRakClient)
		g_SAMP->pRakClientInterface = g_RakClient;
	delete g_HookedRakClient;
	g_HookedRakClient = nullptr;
}
