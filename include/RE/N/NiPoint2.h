#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class NiPoint2
	{
	public:
		// members
		float x;  // 0
		float y;  // 4
	};
	static_assert(sizeof(NiPoint2) == 0x8);
}
