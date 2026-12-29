#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/H/hkArray.h"
#include "RE/H/hkVector4.h"
#include "RE/M/MemoryManager.h"

namespace RE
{
	class hkContactPoint;
	class hkpCharacterProxy;
	class hkpRigidBody;
	struct hkpRootCdPoint;
	struct hkpSimplexSolverInput;

	struct hkpCharacterObjectInteractionEvent
	{
	public:
		// members
		hkVector4     position;           // 00
		hkVector4     normal;             // 10
		float         objectImpulse;      // 20
		float         timestep;           // 24
		float         projectedVelocity;  // 28
		float         objectMassInv;      // 2C
		hkpRigidBody* body;               // 30
		std::uint64_t pad38;              // 38
	};
	static_assert(sizeof(hkpCharacterObjectInteractionEvent) == 0x40);

	struct hkpCharacterObjectInteractionResult
	{
	public:
		// members
		hkVector4 objectImpulse;    // 00
		hkVector4 impulsePosition;  // 10
	};
	static_assert(sizeof(hkpCharacterObjectInteractionResult) == 0x20);

	class hkpCharacterProxyListener
	{
	public:
		inline static constexpr auto RTTI = RTTI_hkpCharacterProxyListener;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~hkpCharacterProxyListener();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ProcessConstraintsCallback(const hkpCharacterProxy* a_proxy, const hkArray<hkpRootCdPoint>& a_manifold, hkpSimplexSolverInput& a_input);                  // 01 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ContactPointAddedCallback(const hkpCharacterProxy* a_proxy, const hkpRootCdPoint& a_point);                                                               // 02 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ContactPointRemovedCallback(const hkpCharacterProxy* a_proxy, const hkpRootCdPoint& a_point);                                                             // 03 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void CharacterInteractionCallback(hkpCharacterProxy* a_proxy, hkpCharacterProxy* a_otherProxy, const hkContactPoint& a_contact);                               // 04 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ObjectInteractionCallback(hkpCharacterProxy* a_proxy, const hkpCharacterObjectInteractionEvent& a_input, hkpCharacterObjectInteractionResult& a_output);  // 05 - { return; }

		TES_HEAP_REDEFINE_NEW();
	};
	static_assert(sizeof(hkpCharacterProxyListener) == 0x8);
}
