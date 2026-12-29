#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/A/ActorValues.h"

namespace RE
{
	class ActorValueOwner
	{
	public:
		inline static constexpr auto RTTI = RTTI_ActorValueOwner;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~ActorValueOwner();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float              GetActorValue(ActorValue a_akValue);                                                      // 01 - { return 0.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float              GetPermanentActorValue(ActorValue a_akValue);                                             // 02 - { return 0.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual float              GetBaseActorValue(ActorValue a_akValue);                                                  // 03 - { return 0.0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void               SetBaseActorValue(ActorValue a_akValue, float a_value);                                   // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void               ModActorValue(ActorValue a_akValue, float a_value);                                       // 05 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void               RestoreActorValue(ACTOR_VALUE_MODIFIER a_modifier, ActorValue a_akValue, float a_value);  // 06 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void               SetActorValue(ActorValue a_akValue, float a_value);                                       // 07 - { SetBaseActorValue(a_akValue, a_value); }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool GetIsPlayerOwner() const;                                                                 // 08 - { return false; }

		[[nodiscard]] float GetArmorRatingSkillMultiplier(float a_skillLevel) const;
		[[nodiscard]] float GetClampedActorValue(ActorValue a_akValue) const;
	};
	static_assert(sizeof(ActorValueOwner) == 0x8);
}
