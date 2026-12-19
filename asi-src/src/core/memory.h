/*
	SA:MP ASI Framework
	Process memory helpers.
*/

#pragma once

#include <Windows.h>

template<typename T>
void WriteMemory(void* addr, T value) {
	DWORD oldProt = 0;
	VirtualProtect(addr, sizeof(T), PAGE_EXECUTE_READWRITE, &oldProt);
	*reinterpret_cast<T*>(addr) = value;
	VirtualProtect(addr, sizeof(T), oldProt, &oldProt);
}

// retAddr defaults to the radar hook's original return address.
bool InjectJmp(unsigned long _offset, void* target, unsigned long retAddr = 0x58334D);
DWORD FindAddress(HMODULE hModule, const char* mem_tofind, size_t strSize);
