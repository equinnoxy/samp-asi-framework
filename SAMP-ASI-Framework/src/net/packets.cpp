/*
	SA:MP ASI Framework
	Incoming packet handling.
*/

#include "HookedRakClient.h"

struct RAKNET_CEF_INTERFACE {
	int ID_TYPE;
	int ID_INTERFACE;
	char BROWSER_URL[150];

};

enum PACKET_ID_CUSTOM_SAMP {
	PACKET_ID_CUSTOM = 222,

};

// Return false to drop the packet (it is deallocated by the caller).
bool OnReceivePacket(Packet* p)
{
	if (p->data == nullptr || p->length == 0)
		return true;
	if (p->data[0] == PACKET_ID_CUSTOM) // packetId
	{
		// handle custom packets here
	}
	return true;
}

// Outgoing packets. Return false to drop the packet; data may be edited in place.
bool OnSendPacket(unsigned char *data, int length)
{
	return true;
}

// Outgoing RPCs. Return false to drop the RPC.
bool OnSendRpc(int rpcId, BitStream *parameters)
{
	return true;
}
