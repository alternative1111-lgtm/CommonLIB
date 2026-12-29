#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkMatrix3.h"

namespace RE
{
	class alignas(0x10) hkRotation : public hkMatrix3
	{
	public:
	};
	static_assert(sizeof(hkRotation) == 0x30);
}
