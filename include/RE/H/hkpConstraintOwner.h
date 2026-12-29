#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkReferencedObject.h"
#include "RE/H/hkpConstraintInfo.h"

namespace RE
{
	class hkpConstraintInstance;

	class hkpConstraintOwner : public hkReferencedObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpConstraintOwner;

		~hkpConstraintOwner() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void AddConstraintToCriticalLockedIsland(hkpConstraintInstance* a_constraint);         // 03 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void RemoveConstraintFromCriticalLockedIsland(hkpConstraintInstance* a_constraint);    // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void AddCallbackRequest(hkpConstraintInstance* a_constraint, std::int32_t a_request);  // 05 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void CheckAccessRW();                                                                  // 06 - { return; }

		// members
		hkpConstraintInfo constraintInfo;  // 10
	};
	static_assert(sizeof(hkpConstraintOwner) == 0x20);
}
