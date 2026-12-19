/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#pragma once

#include "d3drender.h"
#include "devicehook.h"
#include "samp/samp_version.h"

HRESULT __stdcall Hooked_Present(IDirect3DDevice9 *pDevice, CONST RECT *pSrcRect, CONST RECT *pDestRect, HWND hDestWindow, CONST RGNDATA *pDirtyRegion);
HRESULT __stdcall Hooked_Reset(IDirect3DDevice9 *pDevice, D3DPRESENT_PARAMETERS *pPresentParams);

class CD3DHook
{
public:
	// Call after pD3DHook is assigned: the hooks dereference it from the render thread.
	// Checks every 100 ms, for the whole session: the device appears when GTA creates its window, and sampvoice
	// puts a proxy in its place when the connection starts. Serial: timer-thread callbacks never overlap.
	bool install()
	{
		return CreateTimerQueueTimer(&hTimer, NULL, onTimer, this, 0, 100, WT_EXECUTEINTIMERTHREAD) != FALSE;
	};

	// Removes the hooks. Only for an explicit unload (FreeLibrary): a timer callback or hook running at that moment
	// is not waited for.
	void uninstall()
	{
		if (hTimer)
			DeleteTimerQueueTimer(NULL, hTimer, NULL);
		hTimer = NULL;
		hook.unhook();
	};

	~CD3DHook()
	{
		uninstall();
		delete pD3DFont;
		delete pRender;
	};

	DeviceHook hook{ Hooked_Present, Hooked_Reset };
	IDirect3DDevice9 *device = nullptr;	// the device the resources below belong to
	D3DPRESENT_PARAMETERS pPresentParam;

	// pRender is not drawn with by the framework itself; it is initialized for user drawing code.
	CD3DRender *pRender = new CD3DRender(128);
	CD3DFont *pD3DFont = new CD3DFont("Tahoma", 10, FCR_BORDER);
	bool bD3DRenderInit = false;
	DWORD dwLastInitFail = 0;	// GetTickCount() of the last failed render init

private:
	HANDLE hTimer = NULL;

	static void CALLBACK onTimer(void *self, BOOLEAN)
	{
		DeviceHook &hook = ((CD3DHook *) self)->hook;
		hook.hookDevice(*(IDirect3DDevice9 **) 0xC97C28);	// RwD3D9 device, GTA SA 1.0 US
		if (HMODULE samp = GetModuleHandleA("samp.dll"))
			hook.hookDevice(*(IDirect3DDevice9 **) ((DWORD) samp + SAMP_D3DDEVICE_OFFSET));
	}
};

extern CD3DHook *pD3DHook;
