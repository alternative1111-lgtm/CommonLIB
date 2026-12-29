#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkVector4.h"

namespace RE
{
	class hkContactPoint
	{
	public:
		hkVector4 position;          // 00
		hkVector4 separatingNormal;  // 10
	};
	static_assert(sizeof(hkContactPoint) == 0x20);
}
