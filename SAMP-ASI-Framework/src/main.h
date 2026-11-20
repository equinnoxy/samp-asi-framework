/*
	SA:MP ASI Framework
	Author: CentiuS

	Umbrella header for user code. Modules:
	  samp/     SA:MP structures, offsets (samp_version.h) and SAMPFramework API
	  net/      RakNet BitStream, RakClient interface hook, packet handler
	  render/   Direct3D9 Present/Reset hook and 2D renderer/font
	  core/     memory patch helpers
	  features/ optional game patches
*/

#pragma once

#include "samp/samp.h"
#include "net/HookedRakClient.h"
#include "render/d3dhook.h"
#include "core/memory.h"
