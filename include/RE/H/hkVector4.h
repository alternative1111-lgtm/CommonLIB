#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "hkSseMathTypes.h"

namespace RE
{
	class hkVector4
	{
	public:
		// members
		hkQuadReal quad{};  // 00
	};
	static_assert(sizeof(hkVector4) == 0x10);
}
