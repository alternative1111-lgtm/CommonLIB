#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiRefObject.h"
#include "RE/N/NiSmartPointer.h"

namespace RE
{
	class BSDynamicTriShape;
	class BSFadeNode;
	class BSGeometry;
	class bhkAttachmentCollisionObject;
	class bhkBlendCollisionObject;
	class bhkLimitedHingeConstraint;
	class bhkNiCollisionObject;
	class bhkRigidBody;
	class BSLines;
	class BSMultiBoundNode;
	class BSSegmentedTriShape;
	class BSSubIndexTriShape;
	class BSTriShape;
	class NiCloningProcess;
	class NiControllerManager;
	class NiGeometry;
	class NiNode;
	class NiObjectGroup;
	class NiParticles;
	class NiRTTI;
	class NiStream;
	class NiSwitchNode;
	class NiTriBasedGeom;
	class NiTriShape;
	class NiTriStrips;

	NiSmartPointer(NiObject);

	class NiObject : public NiRefObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_NiObject;
		inline static constexpr auto Ni_RTTI = NiRTTI_NiObject;

		~NiObject() override = default;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual const NiRTTI*   GetRTTI() const;                                                            // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiNode*                       AsNode() { return nullptr; }                                                // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiSwitchNode*                 AsSwitchNode() { return nullptr; }                                          // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSFadeNode*                   AsFadeNode() { return nullptr; }                                            // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSMultiBoundNode*             AsMultiBoundNode() { return nullptr; }                                      // 06
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSGeometry*                   AsGeometry() { return nullptr; }                                            // 07
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiTriStrips*                  AsTriStrips() { return nullptr; }                                           // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSTriShape*                   AsTriShape() { return nullptr; }                                            // 09
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSSegmentedTriShape*          AsSegmentedTriShape() { return nullptr; }                                   // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSSubIndexTriShape*           AsSubIndexTriShape() { return nullptr; }                                    // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSDynamicTriShape*            AsDynamicTriShape() { return nullptr; }                                     // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiGeometry*                   AsNiGeometry() { return nullptr; }                                          // 0D
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiTriBasedGeom*               AsNiTriBasedGeom() { return nullptr; }                                      // 0E
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiTriShape*                   AsNiTriShape() { return nullptr; }                                          // 0F
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiParticles*                  AsParticlesGeom() { return nullptr; }                                       // 10
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual BSLines*                      AsLinesGeom() { return nullptr; }                                           // 11
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bhkNiCollisionObject*         AsBhkNiCollisionObject() { return nullptr; }                                // 12
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bhkBlendCollisionObject*      AsBhkBlendCollisionObject() { return nullptr; }                             // 13
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bhkAttachmentCollisionObject* AsBhkAttachmentCollisionObject() { return nullptr; }                        // 14
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bhkRigidBody*                 AsBhkRigidBody() { return nullptr; }                                        // 15
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bhkLimitedHingeConstraint*    AsBhkLimitedHingeConstraint() { return nullptr; }                           // 16
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiObject*                     CreateClone([[maybe_unused]] NiCloningProcess& a_cloning) { return this; }  // 17
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          LoadBinary([[maybe_unused]] NiStream& a_stream) { return; }                 // 18
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          LinkObject([[maybe_unused]] NiStream& a_stream) { return; }                 // 19
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                          RegisterStreamables(NiStream& a_stream);                                    // 1A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          SaveBinary([[maybe_unused]] NiStream& a_stream) { return; }                 // 1B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                          IsEqual(NiObject* a_object);                                                // 1C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          ProcessClone(NiCloningProcess& a_cloning);                                  // 1D
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          PostLinkObject([[maybe_unused]] NiStream& a_stream) { return; }             // 1E
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                          StreamCanSkip() { return false; }                                           // 1F
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual const NiRTTI*   GetStreamableRTTI() const { return GetRTTI(); }                             // 20
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual std::uint32_t   GetBlockAllocationSize() const { return 0; }                                // 21
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual NiObjectGroup*  GetGroup() const { return nullptr; }                                        // 22
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                          SetGroup([[maybe_unused]] NiObjectGroup* a_group) { return; }               // 23
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiControllerManager*          AsNiControllerManager() { return nullptr; }                                 // 24

		void CreateDeepCopy(NiPointer<NiObject>& a_object);
	};
	static_assert(sizeof(NiObject) == 0x10);
}
