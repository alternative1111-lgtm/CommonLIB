#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class TESGlobal;
	class TESWeather;

	struct WeatherType
	{
	public:
		// members
		TESWeather*   weather;  // 00
		std::uint32_t chance;   // 08
		std::uint32_t unk0C;    // 0C
		TESGlobal*    global;   // 10
	};
	static_assert(sizeof(WeatherType) == 0x18);
}
