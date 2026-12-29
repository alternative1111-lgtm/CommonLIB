#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	enum class REGION_DATA_ID;

	class TESFile;
	class TESRegion;
	class TESRegionData;
	class TESRegionDataGrass;
	class TESRegionDataLandscape;
	class TESRegionDataMap;
	class TESRegionDataObjects;
	class TESRegionDataSound;
	class TESRegionDataWeather;

	class TESRegionDataManager
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESRegionDataManager;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~TESRegionDataManager();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegion*                   GetLastLoadedRegion();                                 // 01 - { return lastLoadedRegion; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual TESRegionData* ConstructRegionData(REGION_DATA_ID a_id) const;        // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataObjects*        AsRegionDataObjects(TESRegionData* a_data) const;      // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataWeather*        AsRegionDataWeather(TESRegionData* a_data) const;      // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataMap*            AsRegionDataMap(TESRegionData* a_data) const;          // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataLandscape*      AsRegionDataLandscape(TESRegionData* a_data) const;    // 06
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataGrass*          AsRegionDataGrass(TESRegionData* a_data) const;        // 07
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESRegionDataSound*          AsRegionDataSound(TESRegionData* a_data) const;        // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                         LoadRegionData(TESFile* a_file, TESRegion* a_region);  // 09

		// members
		TESRegion* lastLoadedRegion;  // 08
	};
	static_assert(sizeof(TESRegionDataManager) == 0x10);
}
