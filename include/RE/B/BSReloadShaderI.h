#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/I/ImageSpaceEffect.h"

namespace RE
{
	class BSReloadShaderI
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSReloadShaderI;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_00(void) = 0;  // 00
	};
	static_assert(sizeof(BSReloadShaderI) == 0x8);
}
