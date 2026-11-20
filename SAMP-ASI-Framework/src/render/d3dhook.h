/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#pragma once

#include "d3drender.h"
#include "detours.h"

typedef HRESULT(__stdcall *Prototype_Present)(IDirect3DDevice9 *, CONST RECT *, CONST RECT *, HWND, CONST RGNDATA *);
typedef HRESULT(__stdcall *Prototype_Reset)(IDirect3DDevice9 *, D3DPRESENT_PARAMETERS *);

HRESULT __stdcall Hooked_Present(IDirect3DDevice9 *pDevice, CONST RECT *pSrcRect, CONST RECT *pDestRect, HWND hDestWindow, CONST RGNDATA *pDirtyRegion);
HRESULT __stdcall Hooked_Reset(IDirect3DDevice9 *pDevice, D3DPRESENT_PARAMETERS *pPresentParams);

class CD3DHook
{
public:
	// Call after pD3DHook is assigned: the hooks dereference it from the render thread.
	bool install()
	{
		PDWORD VTable = FindDeviceVTable(0x128000);
		if (VTable == nullptr)
			return false;

		Orginal_Present = (Prototype_Present) VTable[17];
		Orginal_Reset = (Prototype_Reset) VTable[16];
		DetourRestoreAfterWith();
		DetourTransactionBegin();
		DetourUpdateThread(GetCurrentThread());
		DetourAttach(&(PVOID&) Orginal_Present, Hooked_Present);
		DetourAttach(&(PVOID&) Orginal_Reset, Hooked_Reset);
		return DetourTransactionCommit() == NO_ERROR;
	};

	// Removes the hooks. Only for an explicit unload (FreeLibrary).
	void uninstall()
	{
		if (Orginal_Present == nullptr)
			return;

		DetourTransactionBegin();
		DetourUpdateThread(GetCurrentThread());
		DetourDetach(&(PVOID&) Orginal_Present, Hooked_Present);
		DetourDetach(&(PVOID&) Orginal_Reset, Hooked_Reset);
		DetourTransactionCommit();
		Orginal_Present = nullptr;
		Orginal_Reset = nullptr;
	};

	~CD3DHook()
	{
		uninstall();
		delete pD3DFont;
		delete pRender;
	};

	D3DPRESENT_PARAMETERS pPresentParam;

	// pRender is not drawn with by the framework itself; it is initialized for user drawing code.
	CD3DRender *pRender = new CD3DRender(128);
	CD3DFont *pD3DFont = new CD3DFont("Tahoma", 10, FCR_BORDER);
	bool bD3DRenderInit = false;
	DWORD dwLastInitFail = 0;	// GetTickCount() of the last failed render init

	Prototype_Present Orginal_Present = nullptr;
	Prototype_Reset Orginal_Reset = nullptr;

private:
	// Scans d3d9.dll for the CDevice vtable store; nullptr if the pattern is not found.
	PDWORD FindDeviceVTable(DWORD Len)
	{
		char infoBuf[MAX_PATH];
		GetSystemDirectory(infoBuf, MAX_PATH);
		strcat_s(infoBuf, MAX_PATH, "\\d3d9.dll");
		DWORD dwObjBase = (DWORD) LoadLibrary(infoBuf);
		if (dwObjBase == 0)
			return nullptr;

		for (DWORD dwEnd = dwObjBase + Len; dwObjBase < dwEnd; dwObjBase++)
		{
			if ((*(WORD*) (dwObjBase + 0x00)) == 0x06C7 &&
				(*(WORD*) (dwObjBase + 0x06)) == 0x8689 &&
				(*(WORD*) (dwObjBase + 0x0C)) == 0x8689)
			{
				return *(PDWORD*) (dwObjBase + 2);
			}
		}
		return nullptr;
	};
};

extern CD3DHook *pD3DHook;
