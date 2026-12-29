#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSFixedString.h"

namespace RE
{
	namespace BSScript
	{
		struct ILoader;

		class IObjectProcessor
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__IObjectProcessor;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~IObjectProcessor();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual IObjectProcessor* Clone() = 0;                                    // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void              SetLoader(ILoader* a_loader) = 0;               // 02
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual bool              Process(const BSFixedString& a_className) = 0;  // 03
		};
		static_assert(sizeof(IObjectProcessor) == 0x8);
	}
}
