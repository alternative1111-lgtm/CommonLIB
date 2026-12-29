#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	struct alignas(0x10) hkpShapeBuffer
	{
		constexpr char& operator[](std::size_t a_idx) { return buf[a_idx]; }

		char buf[512];
	};
}
