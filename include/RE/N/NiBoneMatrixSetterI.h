#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class NiBoneMatrixSetterI
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiBoneMatrixSetterI;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~NiBoneMatrixSetterI();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_01(void);  // 01
	};
	static_assert(sizeof(NiBoneMatrixSetterI) == 0x8);
}
