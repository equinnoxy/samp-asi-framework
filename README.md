# SAMP ASI Framework (C++)

A small C++ framework for building `.asi` plugins for the GTA: San Andreas multiplayer client **SA:MP**.
It gives you, out of the box:

- a hooked **RakNet client**: inspect or drop incoming packets, send packets and RPCs
- access to **SA:MP internals**: chat, client commands, player/vehicle pools, server info
- **Direct3D 9** drawing (Present/Reset hook, 2D boxes and a bitmap font with `{RRGGBB}` color codes)
- **samp.dll offsets for four client versions** in one `.asi`, picked at runtime
- small memory patching helpers

## Supported SA:MP versions

| Version     | `SampVersion()` | Status |
|-------------|-----------------|--------|
| 0.3.7-R1    | `SAMP_037_R1`   | original target of the framework |
| 0.3.7-R3-1  | `SAMP_037_R3_1` | offsets + versioned structs |
| 0.3.7-R5-1  | `SAMP_037_R5_1` | offsets + versioned structs |
| 0.3.DL-R1   | `SAMP_03DL_R1`  | offsets + versioned structs (no DeathWindow offsets, see below) |

One build works on all of them. `SampVersion()` recognizes the client by the entry point of its `samp.dll`. On any other `samp.dll` nothing is installed.
The offsets were checked in the `samp.dll` of R1, R5-1 and DL-R1. Those of R3-1 come from SAMP-API and are not checked.

## Requirements

- Windows, **Visual Studio 18 (2026)** with the C++ desktop workload (platform toolset `v145`).
  Older Visual Studio versions should work after retargeting the toolset (right-click the project → *Retarget*), but that is not tested.
- **DirectX SDK (June 2010)**: the project uses `d3dx9`. The installer sets the `DXSDK_DIR` environment variable, which the project reads.
- An **ASI loader** in the GTA: SA folder (for example Silent's ASI Loader) to load the plugin.

## Building

1. Open `SAMP-ASI-Framework.sln`, select the `Main | Win32` configuration and build.
   From a terminal:
   ```bat
   msbuild SAMP-ASI-Framework.sln /p:Configuration=Main /p:Platform=Win32
   ```
2. The plugin is written to `Main\SAMP-ASI-Framework.asi`. Copy it into your GTA: San Andreas folder next to the ASI loader.

It is a 32-bit (`Win32`) build only, because SA:MP is a 32-bit process.

## Project layout

```
SAMP-ASI-Framework/
  SAMP-ASI-Framework.vcxproj
  src/
    main.cpp / main.h       DllMain and the init thread; main.h includes every module
    samp/
      samp_version.h        SampVersion() + samp.dll offsets (SAMP_*_OFFSET, SAMP_FUNC_*)
      samp_structs.h        SA:MP structures and enums
      samp.h / samp.cpp     SAMPFramework: the high-level API (pSAMP)
    net/
      BitStream.*           RakNet BitStream
      RakClient.h           RakClient interface, packet/RPC enums
      HookedRakClient.*     RakClient hook (vtable inside samp.dll)
      packets.cpp           OnReceivePacket: your incoming packet handler
    render/
      devicehook.h          vtable hook for Present/Reset, follows device proxies
      d3dhook.*             Present/Reset hook (pD3DHook): draw here
      d3drender.*           CD3DRender (boxes, primitives) and CD3DFont
    core/memory.*           WriteMemory, InjectJmp, FindAddress
    features/radar.*        optional square-radar patch (not installed by default)
  tests/selftest.cpp        runtime self-test (see "Testing")
  vendor/detours/           Microsoft Detours (header + prebuilt lib)
```

## How it works

1. `DllMain` creates the `SAMPFramework` object (`pSAMP`) and starts an init thread. Nothing else runs inside `DllMain`.
2. The init thread waits for `samp.dll` and stops there if `SampVersion()` does not know it. It then installs the Direct3D hooks (`pD3DHook->install()`) and polls `pSAMP->tryInit()` every 100 ms until `samp.dll` has created its network game, chat, input and RakClient objects.
3. `tryInit()` hooks Send, RPC and Receive in the vtable of SA:MP's own RakClient inside `samp.dll`. Incoming packets go through `OnReceivePacket`, outgoing ones through `OnSendPacket` / `OnSendRpc` (`src/net/packets.cpp`).
4. `pSAMP->isInited` becomes `true`. From then on the SA:MP API is usable.

Put your own startup code at the end of `mainThread` in [`src/main.cpp`](SAMP-ASI-Framework/src/main.cpp), after the `tryInit()` loop.

## Usage

All examples assume `#include "main.h"`. They compile against the current headers for every supported version.

### Chat commands and messages

```cpp
static void __cdecl CmdHello(char *params)
{
	pSAMP->addMessageToChat(D3DCOLOR_XRGB(0, 200, 255), "Hello from the ASI! params: %s", params);
}

// in mainThread, after the tryInit() loop:
pSAMP->addClientCommand("hello", CmdHello);   // typing /hello runs CmdHello
```

### Drawing

Add your drawing to `Hooked_Present` in [`src/render/d3dhook.cpp`](SAMP-ASI-Framework/src/render/d3dhook.cpp), before it calls the original `Present`:

```cpp
if (pD3DHook->bD3DRenderInit)
{
	pD3DHook->pRender->D3DBox(10.0f, 300.0f, 220.0f, 24.0f, D3DCOLOR_ARGB(150, 0, 0, 0));
	pD3DHook->pD3DFont->PrintShadow(15.0f, 304.0f, D3DCOLOR_XRGB(255, 255, 255), "{FFAA00}Hello{FFFFFF} world");
}
```

`pRender` and `pD3DFont` are created and kept valid across device resets by the framework. Always check `bD3DRenderInit` first: it is `false` while the device is lost (for example after alt-tab).

### Players

```cpp
if (pSAMP->isInited)
{
	stPlayerPool *players = pSAMP->getPlayers();
	for (int id = 0; id < SAMP_MAX_PLAYERS; id++)
	{
		stRemotePlayer *player = players->pRemotePlayer[id];
		if (!players->iIsListed[id] || player == nullptr)
			continue;

		// MSVC std::string layout: inline buffer for names up to 15 chars, heap pointer otherwise.
		const char *name = player->iNameAllocated > 15 ? player->pszPlayerName : player->szPlayerName;
		pSAMP->addMessageToChat(0xFFFFFFFF, "[%d] %s score=%d ping=%d", id, name, player->iScore, player->iPing);
	}
}
```

### Incoming packets

Edit `OnReceivePacket` in [`src/net/packets.cpp`](SAMP-ASI-Framework/src/net/packets.cpp). Return `false` to drop a packet (SA:MP never sees it):

```cpp
if (p->data[0] == PACKET_ID_CUSTOM)
{
	BitStream bs(p->data, p->length, false);   // wraps the packet, no copy
	bs.IgnoreBits(8);                          // skip the packet id
	int value = 0;
	if (bs.Read(value))
		pSAMP->addMessageToChat(0xFFFFFFFF, "custom packet: %d", value);
	return false;
}
return true;
```

### Sending

```cpp
pSAMP->sendChat("hi");
pSAMP->sendCommand("/help");

BitStream bs;
bs.Write((BYTE) 1);
pSAMP->sendRPC(RPC_RequestSpawn, &bs, HIGH_PRIORITY, RELIABLE, 0, false);
```

Other helpers on `pSAMP`: `dialogResp`, `requestClass`, `sendPic` (pickup), `sendPacket`, `restartGame`, and the getters `getInfo`, `getPlayers`, `getVehicles`, `getChat`, `getInput`, `getRakClientInterface`.

### Raw offsets

[`samp_version.h`](SAMP-ASI-Framework/src/samp/samp_version.h) has, for every version, pointers to SA:MP's global objects (`SAMP_*_OFFSET`) and function addresses (`SAMP_FUNC_*`), all relative to `samp.dll`. Each one turns into the number for the running client:

```cpp
DWORD samp = (DWORD) GetModuleHandleA("samp.dll");
void *game = *(void **) (samp + SAMP_MISC_INFO_OFFSET);   // CGame*
if (game)
	((void(__thiscall *)(void *, int, BOOL)) (samp + SAMP_FUNC_SETCURSORMODE))(game, 3 /* CURSOR_LOCKCAM */, TRUE);
```

Each offset has a comment naming the SAMP-API symbol it comes from. Look up that symbol in [SAMP-API](https://github.com/BlastHackNet/SAMP-API) for the exact signature.

### Memory patches

```cpp
WriteMemory<BYTE>((void *) address, 0x90);              // write with page protection handled
InjectJmp(address, (void *) MyFunction);                // JMP to MyFunction
DWORD found = FindAddress(GetModuleHandleA("samp.dll"), "\x8B\x0D", 2);   // byte pattern search
```

## Things to watch out for

- **Struct layouts outside the core are R1-only.** `stSAMP`, `stSAMPPools`, `stPlayerPool` and `stRemotePlayer` differ per version, so their fields look up the offset of the running client (`SAMP_FIELD`, `SAMP_ARRAY`). You read and write them as usual, but `sizeof`, `offsetof` and `&` do not work on them. `stChatInfo` and `stInputInfo` are the same in all four versions. Everything else in `samp_structs.h` (local player, remote player data, vehicles, objects, textdraws, …) was mapped for 0.3.7-R1. Check SAMP-API before using those on another version, and add a `SampOffset` when it differs, like `SAMP_LOCAL_PLAYER_PED` and `SAMP_REMOTE_PLAYER_PED`.
- **No DeathWindow offsets for 0.3.DL.** SAMP-API's DL file for it is a copy of the R5 one, so `SAMP_KILL_INFO_OFFSET` and `SAMP_FUNC_DEATHLIST_ADD` are 0 for DL. Check for 0 before using them.
- **Threads.** Draw from `Hooked_Present` and call SA:MP functions from the game thread (`Hooked_Present`, command callbacks, packet handler). The init thread is fine for one-off setup like `addClientCommand`, but avoid long-running loops in it that touch SA:MP state.
- **Other RakNet mods (sampvoice, codsmp, RakHook).** Never write `CNetGame::pRakClientInterface`. Those mods each put their own wrapper there; another object in that field can get players kicked by an anti-cheat and can crash sampvoice, which deletes what it finds there. `HookedRakClient.cpp` hooks the vtable underneath all wrappers instead, so load order does not matter. Do not keep the pointer either: call `getRakClientInterface()` each time.
- **Direct3D hook.** `render/devicehook.h` swaps the Present/Reset slots of the device's vtable; it does not patch d3d9 code. sampvoice replaces the device with its own proxy when the connection starts, so the device is checked regularly and every new vtable is hooked too. `pDevice` in `Hooked_Present` can therefore change during a session: do not keep resources for a device without checking it. The device address is for GTA SA 1.0 US.
- **Never do work in `DllMain`.** Loading libraries or installing hooks under the loader lock can deadlock the game. Use the init thread.
- **`BitStream` cannot be copied** (it would double free). Pass it by pointer or reference. A stream that wraps a packet (`BitStream(data, len, false)`) can be edited in place. If you write past its end, it switches to its own copy and the original packet is not changed.
- **Unloading.** On `FreeLibrary` the framework removes the RakClient and D3D hooks. Unloading while the init thread is still waiting for `samp.dll` is not supported. A normal game exit needs nothing.
- **Drawing happens outside `BeginScene`/`EndScene`**, right before `Present`. All common drivers accept this, but the D3D9 specification does not guarantee it.
- **Detours license.** `vendor/detours` is Microsoft Research **Detours Express 3.0** (Build 316). It was released under Microsoft's Detours Express license, which is more restrictive than this project's MIT license (it was aimed at non-commercial use). Read that license before you redistribute builds, or replace it with [Detours 4.x](https://github.com/microsoft/Detours) (MIT, same API).
- **Servers and anti-cheats.** Many servers forbid client modifications. Use this framework responsibly and respect the rules of the servers you play on.

## Testing

`tests/selftest.cpp` runs the parts that work outside the game: BitStream memory ownership (leak checks through the CRT debug heap), color parsing, the memory helpers (it patches and executes real code), and the renderer on a real Direct3D 9 device (resets, device switches, reference counts). From `SAMP-ASI-Framework\` in an *x86 Native Tools Command Prompt*:

```bat
cl /nologo /EHsc /std:c++17 /MTd /D_DEBUG /D_CRT_SECURE_NO_WARNINGS /Isrc /I"%DXSDK_DIR%Include" ^
   tests\selftest.cpp src\net\BitStream.cpp src\core\memory.cpp src\render\d3drender.cpp ^
   /Fe:selftest.exe /link /LIBPATH:"%DXSDK_DIR%Lib\x86" d3d9.lib d3dx9.lib psapi.lib user32.lib gdi32.lib
selftest.exe
```

`tests/rakclient_test.cpp` checks the version detection, the offsets and the RakClient hook against a real `samp.dll` (any supported version, the DLL is not run):

```bat
cl /nologo /EHsc /std:c++17 /MTd /RTC1 /D_CRT_SECURE_NO_WARNINGS /Isrc /I"%DXSDK_DIR%Include" tests\rakclient_test.cpp ^
   src\net\HookedRakClient.cpp src\net\BitStream.cpp /Fe:rakclient_test.exe
rakclient_test.exe "C:\path\to\samp.dll"
```

`tests/devicehook_test.cpp` checks the Direct3D hook with a fake device and proxy:

```bat
cl /nologo /EHsc /std:c++17 /MTd /RTC1 /Isrc tests\devicehook_test.cpp /Fe:devicehook_test.exe
devicehook_test.exe
```

All print `all checks passed`, or one `FAIL` line per broken check. In-game behavior (hooks, offsets, packets) still has to be tested on a real SA:MP client.

## Credits

- **CentiuS**: original author of the SA:MP ASI Framework.
- **Royzen**: the in-game overlay text ("SA:MP CONNECT by Royzen").
- **[Rv_Team](https://gitlab.com/Rv_Team/samp-framework-c)**: the original GitLab repository this project comes from.
- **[SAMP-API](https://github.com/BlastHackNet/SAMP-API)** by BlastHackNet (LUCHARE and contributors, MIT license): source of the multi-version offsets and of the struct layouts the versioned structs were checked against.
- **[equinnoxy](https://github.com/equinnoxy)**: modular project layout, multi-version support, the Visual Studio project, bug and memory fixes, self-test.
- **Microsoft Detours**: function hooking (`vendor/detours`).
- **RakNet**: the `BitStream` implementation and RakClient interface are derived from RakNet.

## License

[MIT](LICENSE). Third-party code keeps its own license: Microsoft Detours (see "Detours license" above), RakNet-derived code and the SAMP-API-derived offsets (MIT).
