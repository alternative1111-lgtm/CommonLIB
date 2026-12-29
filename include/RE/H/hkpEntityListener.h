#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class hkpEntity;

	class hkpEntityListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpEntityListener;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~hkpEntityListener();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void EntityAddedCallback(hkpEntity* a_entity);          // 01 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void EntityRemovedCallback(hkpEntity* a_entity);        // 02 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void EntityShapeSetCallback(hkpEntity* a_entity);       // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void EntitySetMotionTypeCallback(hkpEntity* a_entity);  // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void EntityDeletedCallback(hkpEntity* a_entity);        // 05 - { return; }
	};
	static_assert(sizeof(hkpEntityListener) == 0x8);
}
