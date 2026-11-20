/*
	SA:MP ASI Framework
	Author: CentiuS
*/

#include "d3dhook.h"
#include "samp/samp.h"

HRESULT __stdcall Hooked_Present(IDirect3DDevice9 *pDevice, CONST RECT *pSrcRect, CONST RECT *pDestRect, HWND hDestWindow, CONST RGNDATA *pDirtyRegion)
{
	if (!pDevice)
		return pD3DHook->Orginal_Present(pDevice, pSrcRect, pDestRect, hDestWindow, pDirtyRegion);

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

	return pD3DHook->Orginal_Present(pDevice, pSrcRect, pDestRect, hDestWindow, pDirtyRegion);
}

HRESULT __stdcall Hooked_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS *pPresentParams)
{
	if (!pDevice)
		return pD3DHook->Orginal_Reset(pDevice, pPresentParams);

	// Release D3DPOOL_DEFAULT resources unconditionally: a partial init (renderer ok, font failed)
	// still owns a vertex buffer, and Reset fails while any of them is alive.
	pD3DHook->pD3DFont->Invalidate();
	pD3DHook->pRender->Invalidate();
	pD3DHook->bD3DRenderInit = false;

	HRESULT ret = pD3DHook->Orginal_Reset(pDevice, pPresentParams);

	// Resources are recreated by Hooked_Present once the device is usable again.
	if (ret == D3D_OK)
		pD3DHook->pPresentParam = *pPresentParams;

	return ret;
}
