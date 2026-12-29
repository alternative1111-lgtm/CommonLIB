#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkVector4.h"

namespace RE
{
	class hkQuaternion
	{
	public:
		hkVector4 vec;  // 00
	};
	static_assert(sizeof(hkQuaternion) == 0x10);
}
