#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	namespace BSResource
	{
		class Location;

		class LocationTraverser
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSResource__LocationTraverser;

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void ProcessName(const char* a_name, Location& a_location) = 0;  // 00
		};
		static_assert(sizeof(LocationTraverser) == 0x8);
	}
}
