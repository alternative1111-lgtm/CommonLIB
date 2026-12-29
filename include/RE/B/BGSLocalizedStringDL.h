#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BGSLocalizedStringDL
	{
	public:
		// members
		std::uint32_t id;  // 0
	};
	static_assert(sizeof(BGSLocalizedStringDL) == 0x4);
}
