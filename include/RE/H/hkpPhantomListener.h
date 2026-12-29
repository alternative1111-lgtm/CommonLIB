#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class hkpPhantom;

	class hkpPhantomListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpPhantomListener;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~hkpPhantomListener();  // 00

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void PhantomAddedCallback(hkpPhantom* a_phantom);     // 01 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void PhantomRemovedCallback(hkpPhantom* a_phantom);   // 02 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void PhantomShapeSetCallback(hkpPhantom* a_phantom);  // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void PhantomDeletedCallback(hkpPhantom* a_phantom);   // 04 - { return; }
	};
	static_assert(sizeof(hkpPhantomListener) == 0x8);
}
