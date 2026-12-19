/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#include "d3dhook.h"
#include "samp/samp.h"

// Releases D3DPOOL_DEFAULT resources unconditionally: a partial init (renderer ok, font failed)
// still owns a vertex buffer, and Reset fails while any of them is alive.
static void ReleaseDeviceResources()
{
	pD3DHook->pD3DFont->Invalidate();
	pD3DHook->pRender->Invalidate();
	pD3DHook->bD3DRenderInit = false;
}

HRESULT __stdcall Hooked_Present(IDirect3DDevice9 *pDevice, CONST RECT *pSrcRect, CONST RECT *pDestRect, HWND hDestWindow, CONST RGNDATA *pDirtyRegion)
{
	const DeviceHook::Entry &orig = pD3DHook->hook.original(pDevice);
	if (!pDevice || pD3DHook->hook.depth)	// nested: a proxy device passes the frame on, it is drawn already
		return orig.Present(pDevice, pSrcRect, pDestRect, hDestWindow, pDirtyRegion);
	pD3DHook->hook.depth++;

	if (pD3DHook->device != pDevice)
	{
		// The game moved to another device (sampvoice's proxy): nothing made on the old one is used any more.
		ReleaseDeviceResources();
		pD3DHook->device = pDevice;
	}

	if (pD3DHook->bD3DRenderInit == false)
	{
		// While the device is lost (alt-tab, minimized) resource creation fails, so do not try every frame.
		// After a failure on a healthy device, retry at most once per second.
		DWORD dwNow = GetTickCount();
		if (pDevice->TestCooperativeLevel() == D3D_OK && dwNow - pD3DHook->dwLastInitFail >= 1000)
		{
			pD3DHook->bD3DRenderInit = SUCCEEDED(pD3DHook->pRender->Initialize(pDevice))
				&& SUCCEEDED(pD3DHook->pD3DFont->Initialize(pDevice));

			if (pD3DHook->bD3DRenderInit == false)
				pD3DHook->dwLastInitFail = dwNow;
		}
	}

	if (pD3DHook->bD3DRenderInit && !pSAMP->isInited)
		pD3DHook->pD3DFont->Print(1, 1, D3DCOLOR_ARGB(255, rand() % 255, rand() % 255, rand() % 255), "SA:MP CONNECT by Royzen", true);

	HRESULT ret = orig.Present(pDevice, pSrcRect, pDestRect, hDestWindow, pDirtyRegion);
	pD3DHook->hook.depth--;
	return ret;
}

HRESULT __stdcall Hooked_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS *pPresentParams)
{
	const DeviceHook::Entry &orig = pD3DHook->hook.original(pDevice);
	if (!pDevice || pD3DHook->hook.depth)
		return orig.Reset(pDevice, pPresentParams);

	ReleaseDeviceResources();

	pD3DHook->hook.depth++;
	HRESULT ret = orig.Reset(pDevice, pPresentParams);
	pD3DHook->hook.depth--;

	// Resources are recreated by Hooked_Present once the device is usable again.
	if (ret == D3D_OK)
		pD3DHook->pPresentParam = *pPresentParams;

	return ret;
}
