#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkArray.h"
#include "RE/H/hkpPhantomType.h"
#include "RE/H/hkpWorldObject.h"

namespace RE
{
	class hkAabb;
	class hkpCollidable;
	class hkpPhantomListener;
	class hkpPhantomOverlapListener;

	class hkpPhantom : public hkpWorldObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpPhantom;

		~hkpPhantom() override;  // 00

		// override (hkpWorldObject)
		void CalcContentStatistics(hkStatisticsCollector* a_collector, const hkClass* a_class) const override;  // 02

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual hkpPhantomType GetType() const = 0;                                                  // 06
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           CalcAabb(hkAabb& a_aabb) = 0;                                         // 07
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           AddOverlappingCollidable(hkpCollidable* a_collidable) = 0;            // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool           IsOverlappingCollidableAdded(const hkpCollidable* a_collidable) = 0;  // 09
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           RemoveOverlappingCollidable(hkpCollidable* a_collidable) = 0;         // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           EnsureDeterministicOrder() = 0;                                       // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual hkpPhantom*    Clone() const = 0;                                                    // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           UpdateShapeCollectionFilter();                                        // 0D - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void           DeallocateInternalArrays();                                           // 0E

		// members
		hkArray<hkpPhantomOverlapListener*> overlapListeners;  // D0
		hkArray<hkpPhantomListener*>        phantomListeners;  // E0
	};
	static_assert(sizeof(hkpPhantom) == 0xF0);
}
