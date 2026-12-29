#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/G/GFxValue.h"
#include "RE/G/GPtr.h"
#include "RE/M/MemoryManager.h"

namespace RE
{
	class FxDelegateArgs;
	class GFxMovieView;
	class UIMessage;

	class HUDObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_HUDObject;

		struct HudComponents
		{
			enum HudComponent : std::uint32_t
			{
				kThis = 0,
				kHudElements,
				kQuestUpdateBaseInstance,
				kEnemyHealthMeter,
				kStealthMeterInstance,
				kSneakAnimInstance,
				kBracketsInstance,
				kRolloverNameInstance,
				kSneakTextHolder,
				kSneakTextInstance
			};
		};
		using HudComponent = HudComponents::HudComponent;

		HUDObject(GFxMovieView* a_view);
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~HUDObject();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Update() = 0;                                    // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool ProcessMessage(UIMessage* a_message);            // 02 - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void RegisterHUDComponent(FxDelegateArgs& a_params);  // 03 - { root = a_params[0]; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void CleanUp();                                       // 04 - { return; }

		TES_HEAP_REDEFINE_NEW();

		// members
		GPtr<GFxMovieView> view;  // 08
		GFxValue           root;  // 10 - kDisplayObject - "_level0.HUDMovieBaseInstance"
	};
	static_assert(sizeof(HUDObject) == 0x28);
}
