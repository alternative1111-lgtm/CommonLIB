#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSTArray.h"
#include "RE/B/BSTHashMap.h"
#include "RE/N/NiRefObject.h"
#include "RE/S/SetEventData.h"

namespace RE
{
	class AttackAnimationArrayMap :
		public NiRefObject,                                              // 00
		public BSTHashMap<std::uint32_t, BSTArray<SetEventData> const*>  // 10
	{
	public:
		inline static constexpr auto RTTI = RTTI_AttackAnimationArrayMap;

		// hash key (hiword = right hand | loward = left hand)
		enum HashKey : std::uint32_t
		{
			kHandToHandMelee,
			kOneHandSword,
			kOneHandDagger,
			kOneHandAxe,
			kOneHandMace,
			kTwoHandSword,
			kTwoHandAxe,
			kBow,
			kStaff,
			kCrossbow,
			kSpell,
			kShield
		};

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~AttackAnimationArrayMap();  // 00
	};
	static_assert(sizeof(AttackAnimationArrayMap) == 0x40);
}
