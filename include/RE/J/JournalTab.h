#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/F/FxDelegateHandler.h"
#include "RE/G/GPtr.h"

namespace RE
{
	class GFxMovieView;

	class JournalTab : public FxDelegateHandler
	{
	public:
		inline static constexpr auto RTTI = RTTI_JournalTab;

		~JournalTab() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_02(void);  // 02 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_03(void);  // 03 - { return; }

		// members
		GPtr<GFxMovieView> view;  // 10
	};
	static_assert(sizeof(JournalTab) == 0x18);
}
