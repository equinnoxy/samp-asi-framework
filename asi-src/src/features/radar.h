/*
	SA:MP ASI Framework
	Square radar blip clamp (replacement for GTA's CRadar::LimitRadarPoint).
	Not installed by default: InjectJmp(<call site>, LimitRadarPoint) to enable.
*/

#pragma once

struct vec { float x, y; };
float __cdecl LimitRadarPoint(vec* point);
