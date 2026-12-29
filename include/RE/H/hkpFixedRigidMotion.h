#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkpKeyframedRigidMotion.h"

namespace RE
{
	class hkpFixedRigidMotion : public hkpKeyframedRigidMotion
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpFixedRigidMotion;

		~hkpFixedRigidMotion() override;  // 00

		// override (hkpKeyframedRigidMotion)
		void SetLinearVelocity(const hkVector4& a_newVel) override;         // 10 - { return; }
		void SetAngularVelocity(const hkVector4& a_newVel) override;        // 11 - { return; }
		void SetStepPosition(float a_position, float a_timestep) override;  // 1A - { return; }

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void GetPositionAndVelocities(hkpMotion* a_motionOut);  // 1C
	};
	static_assert(sizeof(hkpFixedRigidMotion) == 0x140);
}
