/*
	Test of render/devicehook.h with fake devices: a real one and a proxy like sampvoice's.
	Same file in samp-framework-c, sw-admin-panel and samp-custom-models.

	Build and run from the folder with src\ and tests\ in an x86 Native Tools Command Prompt:
	  cl /nologo /EHsc /std:c++17 /MTd /RTC1 /Isrc tests\devicehook_test.cpp /Fe:devicehook_test.exe
	  devicehook_test.exe
*/

#include <Windows.h>
#include <stdio.h>
#include "render/devicehook.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { printf("FAIL line %d  %s\n", __LINE__, #x); failures++; } } while (0)

static HRESULT __stdcall Hook_Present(IDirect3DDevice9 *, CONST RECT *, CONST RECT *, HWND, CONST RGNDATA *);
static HRESULT __stdcall Hook_Reset(IDirect3DDevice9 *, D3DPRESENT_PARAMETERS *);
static DeviceHook g_hook(Hook_Present, Hook_Reset);

static void *g_realVt[20], *g_proxyVt[20];
static void **g_real = g_realVt, **g_proxy = g_proxyVt;
#define REAL ((IDirect3DDevice9 *) &g_real)
#define PROXY ((IDirect3DDevice9 *) &g_proxy)
static int g_drawn, g_realPresents, g_proxyPresents, g_otherPresents, g_resets;

static HRESULT Present(IDirect3DDevice9 *d) { return ((Prototype_Present) (*(void ***) d)[17])(d, 0, 0, 0, 0); }
static HRESULT Reset(IDirect3DDevice9 *d) { return ((Prototype_Reset) (*(void ***) d)[16])(d, 0); }

static HRESULT __stdcall Hook_Present(IDirect3DDevice9 *d, CONST RECT *a, CONST RECT *b, HWND c, CONST RGNDATA *e)
{
	const DeviceHook::Entry &orig = g_hook.original(d);
	if (g_hook.depth)
		return orig.Present(d, a, b, c, e);
	g_hook.depth++;
	g_drawn++;
	HRESULT r = orig.Present(d, a, b, c, e);
	g_hook.depth--;
	return r;
}
static HRESULT __stdcall Hook_Reset(IDirect3DDevice9 *d, D3DPRESENT_PARAMETERS *p) { return g_hook.original(d).Reset(d, p); }

static HRESULT __stdcall Real_Present(IDirect3DDevice9 *, CONST RECT *, CONST RECT *, HWND, CONST RGNDATA *) { g_realPresents++; return 7; }
static HRESULT __stdcall Real_Reset(IDirect3DDevice9 *, D3DPRESENT_PARAMETERS *) { g_resets++; return 8; }
static HRESULT __stdcall Proxy_Present(IDirect3DDevice9 *, CONST RECT *, CONST RECT *, HWND, CONST RGNDATA *) { g_proxyPresents++; return Present(REAL); }
static HRESULT __stdcall Proxy_Reset(IDirect3DDevice9 *, D3DPRESENT_PARAMETERS *) { return Reset(REAL); }

// another mod that hooks the real device after us
static Prototype_Present g_otherNext;
static HRESULT __stdcall Other_Present(IDirect3DDevice9 *d, CONST RECT *a, CONST RECT *b, HWND c, CONST RGNDATA *e) { g_otherPresents++; return g_otherNext(d, a, b, c, e); }

int main()
{
	setvbuf(stdout, nullptr, _IONBF, 0);
	g_realVt[16] = (void *) Real_Reset, g_realVt[17] = (void *) Real_Present;
	g_proxyVt[16] = (void *) Proxy_Reset, g_proxyVt[17] = (void *) Proxy_Present;

	CHECK(!g_hook.hookDevice(nullptr));
	CHECK(g_hook.hookDevice(REAL));
	CHECK(!g_hook.hookDevice(REAL));
	CHECK(Present(REAL) == 7 && g_drawn == 1 && g_realPresents == 1);

	g_otherNext = (Prototype_Present) g_realVt[17];
	g_realVt[17] = (void *) Other_Present;
	CHECK(!g_hook.hookDevice(REAL));		// still hooked, underneath the other mod

	CHECK(g_hook.hookDevice(PROXY));		// the connection starts: game -> proxy -> other mod -> us -> real
	CHECK(Present(PROXY) == 7);
	CHECK(g_drawn == 2 && g_proxyPresents == 1 && g_otherPresents == 1 && g_realPresents == 2);
	CHECK(Reset(PROXY) == 8 && g_resets == 1);
	CHECK(Present(REAL) == 7 && g_drawn == 3);	// back on the real device
	CHECK(g_hook.depth == 0);

	g_hook.unhook();
	CHECK(g_proxyVt[17] == (void *) Proxy_Present && g_proxyVt[16] == (void *) Proxy_Reset);
	CHECK(g_realVt[17] == (void *) Other_Present && g_realVt[16] == (void *) Real_Reset);

	printf(failures ? "%d check(s) FAILED\n" : "all checks passed\n", failures);
	return failures ? 1 : 0;
}
