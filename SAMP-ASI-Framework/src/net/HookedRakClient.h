/*
	RakClient hook. Same file in samp-framework-c, sw-admin-panel and samp-custom-models.

	SA:MP's own RakClient is hooked through its vtable inside samp.dll. CNetGame::pRakClientInterface is
	never written: sampvoice and codsmp (RakHook) each put their own wrapper object in that field.
	Swapping it as well can trip an anti-cheat, and sampvoice later reads the
	field back and deletes it as its own type (heap corruption). RakHook swaps the same field, so it is not
	a way around this.

	All wrappers end up calling samp.dll's RakClient, so these hooks see every packet in any load order:
	incoming first (before the wrappers), outgoing last (after them).
*/

#pragma once

#include <Windows.h>
#include "RakClient.h"

// net/packets.cpp. Return false to drop the packet / RPC. Outgoing data may be edited in place.
bool OnReceivePacket(Packet *p);
bool OnSendPacket(unsigned char *data, int length);
bool OnSendRpc(int rpcId, BitStream *parameters);	// parameters can be nullptr

void **FindRakClientVTable(HMODULE samp);	// nullptr if this samp.dll is not recognised
bool InstallRakClientHook(HMODULE samp);	// false: nothing was hooked
void RemoveRakClientHook();					// explicit unload only
