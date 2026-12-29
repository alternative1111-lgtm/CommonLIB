#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/M/MenuEventHandler.h"

namespace RE
{
	class MapMenu;

	class MapInputHandler : public MenuEventHandler
	{
	public:
		inline static constexpr auto RTTI = RTTI_MapInputHandler;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~MapInputHandler();  // 00

		// members
		MapMenu* mapMenu;  // 10
	};
	static_assert(sizeof(MapInputHandler) == 0x18);
}
