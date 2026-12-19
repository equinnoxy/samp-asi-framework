#include "main.h"
#include <process.h>

SAMPFramework *pSAMP;
CD3DHook *pD3DHook;

void mainThread(void *pvParams)
{
	while (!GetModuleHandleA("samp.dll"))
		Sleep(100);
	if (!SampVersion())
	{
		OutputDebugStringA("SAMP-ASI-Framework: unknown samp.dll version, nothing installed\n");
		return;
	}

	// Hooks are installed here, not in DllMain: LoadLibrary under the loader lock can deadlock.
	pD3DHook = new CD3DHook();
	pD3DHook->install();

	while (!pSAMP->tryInit())
		Sleep(100);

	//strcpy(pSAMP->getInfo()->szIP, "127.0.0.1");
	//pSAMP->getInfo()->ulPort = 7777;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD dwReasonForCall, LPVOID lpReserved)
{
	switch (dwReasonForCall)
	{
		case DLL_PROCESS_ATTACH:
		{
			DisableThreadLibraryCalls(hModule);
			pSAMP = new SAMPFramework();
			_beginthread(mainThread, 0, NULL);
			break;
		}
		case DLL_PROCESS_DETACH:
		{
			// lpReserved != NULL: the process is exiting, other threads are already gone and the
			// OS reclaims everything, so touching game state would only risk a crash on exit.
			// Only an explicit FreeLibrary must undo the hooks, or the game would call into unloaded code.
			// Not handled: unloading while mainThread is still waiting for samp.dll.
			if (lpReserved == NULL)
			{
				delete pD3DHook;
				pD3DHook = nullptr;
				if (pSAMP)
					pSAMP->shutdown();
				delete pSAMP;
				pSAMP = nullptr;
			}
			break;
		}
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
			break;
	}
	return TRUE;
}
