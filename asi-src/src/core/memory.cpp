/*
	SA:MP ASI Framework
	Process memory helpers.
*/

#include "memory.h"
#include <Psapi.h>
#include <string.h>

// Hands out small executable slots from shared 4 KB pages instead of one page per hook.
// ponytail: not thread-safe and never freed; hooks are installed once from the init thread
static unsigned char* AllocTrampoline(size_t size)
{
	static unsigned char* pPage = nullptr;
	static size_t used = 0x1000;

	if (used + size > 0x1000)
	{
		pPage = (unsigned char*)VirtualAlloc(0, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
		if (pPage == nullptr)
			return nullptr;
		used = 0;
	}

	unsigned char* pSlot = pPage + used;
	used += size;
	return pSlot;
}

// Writes a JMP at _offset to a trampoline: JMP target, followed by JMP retAddr
// (reached only if target jumps back to trampoline + 5).
bool InjectJmp(unsigned long _offset, void* target, unsigned long retAddr) {

	unsigned char* pBlock = AllocTrampoline(16);
	if (pBlock == nullptr)
		return false;

	// Build the trampoline before the hook goes live, so no thread can jump into an empty slot.
	unsigned long offs = (DWORD)target - ((DWORD)pBlock + 5);
	pBlock[0] = 0xE9;
	memcpy(pBlock + 1, &offs, sizeof(offs));
	offs = retAddr - ((DWORD)pBlock + 5 + 5);
	pBlock[5] = 0xE9;
	memcpy(pBlock + 6, &offs, sizeof(offs));
	FlushInstructionCache(GetCurrentProcess(), pBlock, 10);

	unsigned long Protection;
	if (!VirtualProtect((void*)_offset, 5, PAGE_EXECUTE_READWRITE, &Protection))
		return false;
	offs = (DWORD)pBlock - (_offset + 5);
	*reinterpret_cast<unsigned char*>(_offset) = 0xE9;
	memcpy((LPVOID)(_offset + 1), &offs, 4);
	VirtualProtect((void*)_offset, 5, Protection, &Protection);
	FlushInstructionCache(GetCurrentProcess(), (void*)_offset, 5);
	return true;
}

DWORD FindAddress(HMODULE hModule, const char* mem_tofind, size_t strSize) {
	MODULEINFO moduleInfo;
	if (strSize == 0 || !GetModuleInformation(GetCurrentProcess(), hModule, &moduleInfo, sizeof(moduleInfo)))
		return 0;
	if (moduleInfo.SizeOfImage < strSize + 1)
		return 0;

	// Same range as before (whole image), but memchr skips to candidates of the first byte
	// instead of running memcmp at every address.
	const unsigned char* cur = reinterpret_cast<const unsigned char*>(hModule);
	const unsigned char* end = cur + moduleInfo.SizeOfImage - 1 - strSize;
	const unsigned char first = (unsigned char)mem_tofind[0];

	while (cur < end) {
		cur = (const unsigned char*)memchr(cur, first, end - cur);
		if (cur == nullptr)
			break;
		if (memcmp(cur, mem_tofind, strSize) == 0)
			return reinterpret_cast<DWORD>(cur);
		cur++;
	}
	return 0;
}
