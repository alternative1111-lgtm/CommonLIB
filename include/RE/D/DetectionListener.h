#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiRefObject.h"

namespace RE
{
	class DetectionListener : public NiRefObject
	{
	public:
		inline static constexpr auto RTTI = RTTI_DetectionListener;

		~DetectionListener() override;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_02(void) = 0;  // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_03(void);      // 03 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_04(void);      // 04 - { return; }
	};
	static_assert(sizeof(DetectionListener) == 0x10);
}
