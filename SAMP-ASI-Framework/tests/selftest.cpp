/*
	Runtime self-test for the parts of the framework that can run outside the game:
	BitStream ownership, hex colors, memory helpers and the D3D9 renderer (real HAL device).

	Build and run from SAMP-ASI-Framework\ in an x86 Developer Command Prompt:
	  cl /nologo /EHsc /std:c++17 /MTd /D_DEBUG /D_CRT_SECURE_NO_WARNINGS /Isrc /I"%DXSDK_DIR%Include" ^
	     tests\selftest.cpp src\net\BitStream.cpp src\core\memory.cpp src\render\d3drender.cpp ^
	     /Fe:selftest.exe /link /LIBPATH:"%DXSDK_DIR%Lib\x86" d3d9.lib d3dx9.lib psapi.lib user32.lib gdi32.lib
	  selftest.exe
*/

#include <crtdbg.h>
#include <stdio.h>
#include <string.h>
#include "net/BitStream.h"
#include "core/memory.h"
#include <d3d9.h>
#include <d3dx9.h>
// White-box access to renderer internals (texture pointer, vertex count) for the checks below.
#define private public
#include "render/d3drender.h"
#undef private

D3DCOLOR hex_to_color(const char *str, int len);

static int failures = 0;
#define CHECK(x) do { if (!(x)) { printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #x); failures++; } } while (0)

static bool NoLeakSince(const _CrtMemState &before)
{
	_CrtMemState after, diff;
	_CrtMemCheckpoint(&after);
	return !_CrtMemDifference(&diff, &before, &after);
}

static void TestBitStream()
{
	// Growth past the 256-byte stack buffer and read-back.
	{
		BitStream bs;
		for (int i = 0; i < 1000; i++)
			bs.Write(i);
		CHECK(bs.GetNumberOfBytesUsed() == 4000);
		bool ok = true;
		for (int i = 0, v = 0; i < 1000; i++)
			ok = ok && bs.Read(v) && v == i;
		CHECK(ok);
	}

	_CrtMemState mem;

	// Copying exactly 256 bytes used to malloc but never free.
	{
		unsigned char buf[256] = { 0 };
		_CrtMemCheckpoint(&mem);
		{ BitStream bs(buf, sizeof(buf), true); }
		CHECK(NoLeakSince(mem));
	}

	// SetData used to drop an owned heap buffer.
	{
		unsigned char ext[4] = { 0 };
		_CrtMemCheckpoint(&mem);
		{
			BitStream bs;
			for (int i = 0; i < 200; i++)
				bs.Write(i);
			bs.SetData(ext);
		}
		CHECK(NoLeakSince(mem));
	}

	// In-place write into a foreign buffer must stay in place (packet editing pattern).
	{
		unsigned char buf[8] = { 0 };
		BitStream bs(buf, sizeof(buf), false);
		bs.SetWriteOffset(0);
		bs.Write((int) 0x11223344);
		CHECK(bs.GetData() == buf);
		CHECK(*(int *) buf == 0x11223344);
	}

	// Growing a foreign buffer must copy it instead of realloc-ing memory we do not own.
	{
		unsigned char buf[8];
		memset(buf, 0xAA, sizeof(buf));
		_CrtMemCheckpoint(&mem);
		{
			BitStream bs(buf, sizeof(buf), false);
			for (int i = 0; i < 100; i++)
				bs.Write(i);
			CHECK(bs.GetData() != buf);
			CHECK(bs.GetNumberOfBytesUsed() == 8 + 400);
		}
		CHECK(NoLeakSince(mem));
		bool untouched = true;
		for (unsigned char b : buf)
			untouched = untouched && b == 0xAA;
		CHECK(untouched);
	}

	// Zero-length copied stream, then write.
	{
		_CrtMemCheckpoint(&mem);
		{
			BitStream bs((unsigned char *) "", 0, true);
			bs.Write(5);
			int v = 0;
			CHECK(bs.Read(v) && v == 5);
		}
		CHECK(NoLeakSince(mem));
	}
}

static void TestHexColor()
{
	CHECK(hex_to_color("FF0000", 6) == 0xFFFF0000);
	CHECK(hex_to_color("ff0000", 6) == 0xFFFF0000);
	CHECK(hex_to_color("80aBcDeF", 8) == 0x80ABCDEF);
	// The old lowercase bug returned value | 0x20, visible only with a zero high nibble.
	CHECK(hex_to_color("0a0b0c", 6) == 0xFF0A0B0C);
	CHECK(hex_to_color("0123456789ABCDEF0123", 20) == 0);
}

static int __cdecl ReturnsTwo() { return 2; }

static void TestMemory()
{
	static const char pattern[] = "\x13\x37selftest-unique-pattern\x42";
	DWORD found = FindAddress(GetModuleHandle(NULL), pattern, sizeof(pattern) - 1);
	CHECK(found != 0 && memcmp((void *) found, pattern, sizeof(pattern) - 1) == 0);

	char missing[16];
	for (int i = 0; i < 16; i++)
		missing[i] = (char) (0xF1 ^ (i * 37));
	CHECK(FindAddress(GetModuleHandle(NULL), missing, sizeof(missing)) == 0);
	CHECK(FindAddress(GetModuleHandle(NULL), pattern, 0) == 0);

	// Patch a "mov eax, 1; ret" stub and make sure it now runs ReturnsTwo.
	unsigned char *stub = (unsigned char *) VirtualAlloc(0, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	const unsigned char code[] = { 0xB8, 0x01, 0x00, 0x00, 0x00, 0xC3 };
	memcpy(stub, code, sizeof(code));
	CHECK(((int (__cdecl *)()) stub)() == 1);
	CHECK(InjectJmp((unsigned long) stub, (void *) ReturnsTwo, 0x12345678));
	CHECK(((int (__cdecl *)()) stub)() == 2);

	// Second JMP of the trampoline must target retAddr.
	unsigned char *tramp = stub + 5 + *(int *) (stub + 1);
	CHECK(tramp[0] == 0xE9 && tramp[5] == 0xE9);
	CHECK((unsigned long) (tramp + 10 + *(int *) (tramp + 6)) == 0x12345678);

	// Trampolines share one page.
	unsigned char *stub2 = stub + 0x100;
	memcpy(stub2, code, sizeof(code));
	CHECK(InjectJmp((unsigned long) stub2, (void *) ReturnsTwo));
	unsigned char *tramp2 = stub2 + 5 + *(int *) (stub2 + 1);
	CHECK(tramp2 == tramp + 16);
	CHECK(((int (__cdecl *)()) stub2)() == 2);
}

static IDirect3DDevice9 *CreateDevice(IDirect3D9 *d3d, HWND hwnd, D3DPRESENT_PARAMETERS &pp)
{
	memset(&pp, 0, sizeof(pp));
	pp.Windowed = TRUE;
	pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
	pp.BackBufferFormat = D3DFMT_UNKNOWN;
	pp.hDeviceWindow = hwnd;
	IDirect3DDevice9 *dev = NULL;
	if (FAILED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hwnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dev)))
		return NULL;
	return dev;
}

static ULONG RefCount(IUnknown *p)
{
	p->AddRef();
	return p->Release();
}

static void TestRenderer()
{
	HWND hwnd = CreateWindowA("STATIC", "selftest", WS_OVERLAPPEDWINDOW, 0, 0, 320, 240, NULL, NULL, NULL, NULL);
	IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
	D3DPRESENT_PARAMETERS pp, pp2;
	IDirect3DDevice9 *dev = d3d ? CreateDevice(d3d, hwnd, pp) : NULL;
	if (dev == NULL)
	{
		printf("SKIP renderer: no D3D9 HAL device\n");
		return;
	}

	CD3DRender *r = new CD3DRender(128);
	CD3DFont *font = new CD3DFont("Tahoma", 10, FCR_BORDER);
	CHECK(SUCCEEDED(r->Initialize(dev)));
	CHECK(SUCCEEDED(font->Initialize(dev)));
	CHECK(SUCCEEDED(font->Initialize(dev)));	// idempotent: must not leak a second texture/buffer
	IDirect3DTexture9 *tex = font->m_pD3Dtex;

	dev->BeginScene();
	CHECK(font->Print(1, 1, 0xFFFFFFFF, "{FF0000}") == S_OK);	// only a color code: nothing emitted
	CHECK(font->Print(1, 1, 0xFFFFFFFF, "hello {00FF00}world") == S_OK);

	// Empty Begin/End must unlock, so the next Begin can lock again.
	CHECK(SUCCEEDED(r->Begin(D3DPT_TRIANGLELIST)));
	r->End();
	CHECK(SUCCEEDED(r->Begin(D3DPT_TRIANGLELIST)));
	int written = 0;
	for (int i = 0; i < 200; i++)
		written += SUCCEEDED(r->D3DVertex2f(1.0f, 1.0f)) ? 1 : 0;
	CHECK(written == 128);		// capped at the buffer size, no phantom vertices
	CHECK(r->m_curVertex == 128);
	CHECK(r->End() == S_OK);

	// A font created after init must not disable the shared render states.
	CD3DFont *font2 = new CD3DFont("A font name that is clearly longer than thirty-one characters", 8, FCR_NONE);
	CHECK(SUCCEEDED(r->Begin(D3DPT_TRIANGLELIST)));
	r->D3DVertex2f(0, 0); r->D3DVertex2f(1, 0); r->D3DVertex2f(0, 1);
	CHECK(r->End() == S_OK);
	CHECK(SUCCEEDED(font2->Initialize(dev)));
	dev->EndScene();

	// Binding a texture does not AddRef, so Invalidate must not Release it.
	IDirect3DTexture9 *userTex = NULL;
	CHECK(SUCCEEDED(dev->CreateTexture(4, 4, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &userTex, NULL)));
	ULONG refs = RefCount(userTex);
	r->D3DBindTexture(userTex);
	r->Invalidate();
	CHECK(RefCount(userTex) == refs);
	userTex->Release();

	// Reset cycles: no GDI growth (the DIB/HFONT leak) and the MANAGED glyph texture is kept.
	DWORD gdiBefore = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
	for (int i = 0; i < 5; i++)
	{
		font->Invalidate();
		font2->Invalidate();
		r->Invalidate();
		CHECK(dev->Reset(&pp) == D3D_OK);
		CHECK(SUCCEEDED(r->Initialize(dev)));
		CHECK(SUCCEEDED(font->Initialize(dev)));
		CHECK(SUCCEEDED(font2->Initialize(dev)));
	}
	CHECK(GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS) == gdiBefore);
	CHECK(font->m_pD3Dtex == tex);

	// Switching to a new device must drop everything that belonged to the old one.
	IDirect3DDevice9 *dev2 = CreateDevice(d3d, hwnd, pp2);
	CHECK(dev2 != NULL);
	if (dev2)
	{
		delete r;
		delete font2;
		CHECK(SUCCEEDED(font->Initialize(dev2)));
		CHECK(font->m_pDevice == dev2 && font->m_pRender->m_pDevice == dev2);
		CHECK(dev->Release() == 0);	// nothing of ours still holds the old device
		dev = NULL;

		dev2->BeginScene();
		CHECK(font->Print(1, 1, 0xFFFFFFFF, "on the new device") == S_OK);
		dev2->EndScene();

		delete font;
		CHECK(dev2->Release() == 0);	// destructor released the texture, buffers and state blocks
	}
	else
	{
		delete r;
		delete font2;
		delete font;
		dev->Release();
	}

	d3d->Release();
	DestroyWindow(hwnd);
}

int main()
{
	// Report CRT assertions/heap errors on stderr and exit instead of blocking on a message box.
	_CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
	_CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
	_CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
	_set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
	SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);

	TestBitStream();
	TestHexColor();
	TestMemory();
	TestRenderer();
	printf(failures ? "%d check(s) FAILED\n" : "all checks passed\n", failures);
	return failures ? 1 : 0;
}
