#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/P/PlayerInputHandler.h"

namespace RE
{
	class HeldStateHandler : public PlayerInputHandler
	{
	public:
		inline static constexpr auto RTTI = RTTI_HeldStateHandler;

		~HeldStateHandler() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void UpdateHeldStateActive(const ButtonEvent* a_event);  // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void SetHeldStateActive(bool a_flag);                    // 06 - { heldStateActive = a_flag; }

		// members
		bool          heldStateActive;      // 10
		bool          triggerReleaseEvent;  // 11
		std::uint16_t pad12;                // 12
		std::uint32_t pad14;                // 14
	};
	static_assert(sizeof(HeldStateHandler) == 0x18);
}
