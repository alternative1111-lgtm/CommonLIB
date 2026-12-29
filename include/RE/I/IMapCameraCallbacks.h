#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	struct IMapCameraCallbacks
	{
	public:
		inline static constexpr auto RTTI = RTTI_IMapCameraCallbacks;

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_00(void);  // 00
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_01(void);  // 01

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~IMapCameraCallbacks();  // 02
	};
	static_assert(sizeof(IMapCameraCallbacks) == 0x8);
}
