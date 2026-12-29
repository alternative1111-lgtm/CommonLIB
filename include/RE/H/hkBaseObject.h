#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class hkBaseObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkBaseObject;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~hkBaseObject() = default;  // 00
	};
	static_assert(sizeof(hkBaseObject) == 0x8);
}
