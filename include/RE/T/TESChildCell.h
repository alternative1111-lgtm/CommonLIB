#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class TESChildCell
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESChildCell;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~TESChildCell();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESObjectCELL* GetSaveParentCell() = 0;  // 01
	};
	static_assert(sizeof(TESChildCell) == 0x8);
}
