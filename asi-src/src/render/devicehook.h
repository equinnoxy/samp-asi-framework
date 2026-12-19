/*
	Present/Reset hook on IDirect3DDevice9 vtables.
	Same file in samp-framework-c, sw-admin-panel and samp-custom-models.

	The slots are swapped instead of patching the functions' code: the game thread may be running them, and half
	written instructions corrupted the heap inside sampvoice. sampvoice also replaces the device with its own proxy
	when the connection starts, so the game can move to another vtable at any time: hookDevice() is called
	regularly and hooks every new vtable once.

	The original functions are kept per vtable. A proxy's Present calls the real device's Present, which may be
	hooked by us as well (under other mods' hooks); each level has to continue with its own original, or the two
	would call each other forever.
*/

#pragma once

#include <d3d9.h>

typedef HRESULT(__stdcall *Prototype_Present)(IDirect3DDevice9 *, CONST RECT *, CONST RECT *, HWND, CONST RGNDATA *);
typedef HRESULT(__stdcall *Prototype_Reset)(IDirect3DDevice9 *, D3DPRESENT_PARAMETERS *);

class DeviceHook
{
public:
	struct Entry { void **vt; Prototype_Present Present; Prototype_Reset Reset; };

	DeviceHook(Prototype_Present present, Prototype_Reset reset) : m_present(present), m_reset(reset) {}

	// One thread at a time. true: this device's vtable was hooked just now.
	bool hookDevice(IDirect3DDevice9 *dev)
	{
		if (!dev)
			return false;
		void **vt = *(void ***) dev;
		for (LONG i = 0; i < m_count; i++)
			if (m_entries[i].vt == vt)
				return false;	// never twice: a mod on top of us still calls us
		// ponytail: 8 vtables per session; a mod that builds a new vtable on every reconnect would need a list
		if (m_count == MAX_VTABLES || vt[VT_PRESENT] == (void *) m_present)
			return false;

		DWORD old;
		if (!VirtualProtect(&vt[VT_RESET], 2 * sizeof(void *), PAGE_EXECUTE_READWRITE, &old))
			return false;
		m_entries[m_count] = { vt, (Prototype_Present) vt[VT_PRESENT], (Prototype_Reset) vt[VT_RESET] };
		InterlockedIncrement(&m_count);		// the entry is complete before a hook can look it up
		InterlockedExchangePointer(&vt[VT_RESET], (void *) m_reset);
		InterlockedExchangePointer(&vt[VT_PRESENT], (void *) m_present);
		VirtualProtect(&vt[VT_RESET], 2 * sizeof(void *), old, &old);
		return true;
	}

	// The functions to continue with. Only called from the hooks, so there is at least one entry.
	const Entry &original(IDirect3DDevice9 *dev) const
	{
		if (dev)
			for (LONG i = 0; i < m_count; i++)
				if (m_entries[i].vt == *(void ***) dev)
					return m_entries[i];
		return m_entries[0];	// a copied vtable: the first one is the real device's
	}

	// Explicit unload only. A slot another mod hooked after us is left alone.
	void unhook()
	{
		for (LONG i = 0; i < m_count; i++)
		{
			const Entry &e = m_entries[i];
			DWORD old;
			if (!VirtualProtect(&e.vt[VT_RESET], 2 * sizeof(void *), PAGE_EXECUTE_READWRITE, &old))
				continue;
			InterlockedCompareExchangePointer(&e.vt[VT_PRESENT], (void *) e.Present, (void *) m_present);
			InterlockedCompareExchangePointer(&e.vt[VT_RESET], (void *) e.Reset, (void *) m_reset);
			VirtualProtect(&e.vt[VT_RESET], 2 * sizeof(void *), old, &old);
		}
	}

	// > 0 while one of our hooks runs (game thread only): a nested call comes from a proxy and is only passed on.
	int depth = 0;

private:
	enum { VT_RESET = 16, VT_PRESENT = 17, MAX_VTABLES = 8 };
	Prototype_Present m_present;
	Prototype_Reset m_reset;
	Entry m_entries[MAX_VTABLES] = {};
	volatile LONG m_count = 0;
};
