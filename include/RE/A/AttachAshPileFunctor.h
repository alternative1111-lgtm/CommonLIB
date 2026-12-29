#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSPointerHandle.h"
#include "RE/B/BSTSmartPointer.h"
#include "RE/D/DelayFunctor.h"

namespace RE
{
	namespace BSScript
	{
		class IVirtualMachine;
	}

	class TESBoundObject;

	namespace SkyrimScript
	{
		class AttachAshPileFunctor : public DelayFunctor
		{
		public:
			inline static constexpr auto RTTI = RTTI_SkyrimScript____AttachAshPileFunctor;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~AttachAshPileFunctor();  // 00

			// override (DelayFunctor)
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual RE::BSScript::Variable operator()() override;                                                              // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                   IsLatent() const override;                                                          // 02 - { return false; }
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                   SaveImpl(BSStorage& a_storage) const override;                                      // 04
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual FunctorType            GetType() const override;                                                           // 05 - { return 14; }
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool                   LoadImpl(const BSStorage& a_storage, std::uint32_t a_arg2, bool& a_arg3) override;  // 06

			// members
			ActorHandle                                targetActor;  // 10
			std::uint32_t                              pad14;        // 14
			TESBoundObject*                            ashObject;    // 18
			BSTSmartPointer<BSScript::IVirtualMachine> vm;           // 20
		};
		static_assert(sizeof(AttachAshPileFunctor) == 0x28);
	}
}
