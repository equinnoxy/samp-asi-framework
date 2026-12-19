/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#pragma once

#include <atomic>
#include "samp_structs.h"
#include "net/RakClient.h"

class SAMPFramework
{

public:
	// g_SAMP / g_Chat / g_Input belong to samp.dll: never delete them here.

	void addMessageToChat(D3DCOLOR cColor, const char *szMsg, ...);
	void addClientCommand(const char *szCmd, CMDPROC pFunc);
		 
	void sendPacket(BitStream *bsParams);
	void sendRPC(int rpcId, BitStream *bitStream, PacketPriority priority, PacketReliability reliability, char orderingChannel, bool shiftTimestamp);

	void restartGame();

	// Read live on every use: sampvoice, codsmp and others wrap this object, and may replace or delete their wrapper later.
	class RakClientInterface *getRakClientInterface(void) { return g_SAMP ? (RakClientInterface *) g_SAMP->pRakClientInterface : nullptr; };

	struct stSAMP *getInfo(void) { return g_SAMP; };

	struct stPlayerPool *getPlayers(void) { return g_Players; };
	struct stVehiclePool *getVehicles(void) { return g_Vehicles; };

	struct stChatInfo *getChat(void) { return g_Chat; };
	struct stInputInfo *getInput(void) { return g_Input; };

	std::atomic<bool> isInited{ false }; // written by init thread, read by render thread

	void sendPic(WORD wPickupID)
	{
		BitStream bsPickup;
		bsPickup.Write(wPickupID);
		sendRPC(RPC_PickedUpPickup, &bsPickup, HIGH_PRIORITY, RELIABLE, 0, FALSE);
	}

	void dialogResp(WORD wDialogID, BYTE bButtonID, WORD wListBoxItem, const char *szInputResp)
	{
		// The length prefix is one byte: clamp instead of letting (BYTE) wrap 300 into 44.
		size_t len = szInputResp ? strlen(szInputResp) : 0;
		BYTE respLen = (BYTE)(len > 255 ? 255 : len);
		BitStream bsSend;
		bsSend.Write(wDialogID);
		bsSend.Write(bButtonID);
		bsSend.Write(wListBoxItem);
		bsSend.Write(respLen);
		bsSend.Write(szInputResp, respLen);
		sendRPC(RPC_DialogResponse, &bsSend, SYSTEM_PRIORITY, UNRELIABLE, 0, FALSE);
	};

	void requestClass(int classId)
	{
		BitStream bsPickup;
		bsPickup.Write(classId);
		sendRPC(RPC_RequestClass, &bsPickup, HIGH_PRIORITY, RELIABLE, 0, FALSE);
	};

	void sendChat(const char *szMessage)
	{
		BitStream bsSend;
		// RPC_Chat length prefix is a single byte: clamp instead of letting (BYTE) wrap.
		size_t len = szMessage ? strlen(szMessage) : 0;
		BYTE byteTextLen = (BYTE)(len > 255 ? 255 : len);
		bsSend.Write(byteTextLen);
		bsSend.Write(szMessage, byteTextLen);
		sendRPC(RPC_Chat, &bsSend, HIGH_PRIORITY, RELIABLE, 0, FALSE);
	};

	void sendCommand(const char *szCommand)
	{
		BitStream bsParams;
		int iStrlen = strlen(szCommand);
		bsParams.Write(iStrlen);
		bsParams.Write(szCommand, iStrlen);
		sendRPC(RPC_ServerCommand, &bsParams, HIGH_PRIORITY, RELIABLE, 0, FALSE);
	};

	bool tryInit(void);
	void shutdown(void);

private:

	DWORD dwSAMPAddr = 0;
	struct stSAMP *g_SAMP = nullptr;
	struct stPlayerPool *g_Players = nullptr;
	struct stVehiclePool *g_Vehicles = nullptr;
	struct stChatInfo *g_Chat = nullptr;
	struct stInputInfo *g_Input = nullptr;
};

extern SAMPFramework *pSAMP;