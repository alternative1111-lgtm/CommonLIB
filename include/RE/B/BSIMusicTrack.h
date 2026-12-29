#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BSIMusicTrack
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSIMusicTrack;

		enum class TrackType : std::uint32_t
		{
			kSilentTrack = 0xA1A9C4D5,
			kSingleTrack = 0x6ED7E048,
			kPalette = 0x23F678C3
		};

		enum class MUSIC_STATUS
		{
			kInactive = 0,
			kPlaying = 1,
			kPaused = 2,
			kFinishing = 3,
			kFinished = 4
		};

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSIMusicTrack();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoUpdate() = 0;                                    // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoPlay() = 0;                                      // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoPause() = 0;                                     // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoFinish(bool a_immediate, float a_fadeTime) = 0;  // 04
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual float        GetDurationImpl() const = 0;                       // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual TrackType    GetType() const = 0;                               // 06 - CRC32 hash of class name
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool         TestCanPlay() const;                               // 07 - { return true; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual MUSIC_STATUS GetMusicStatus() const;                            // 08 - { return trackStatus; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoSetDuckingAttenuation(std::uint16_t a_ducking);  // 09 - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                       DoClearDucking();                                  // 0A - { return; }

		// members
		stl::enumeration<MUSIC_STATUS, std::uint32_t> trackStatus;  // 08
		std::uint32_t                                 pad0C;        // 0C
	};
	static_assert(sizeof(BSIMusicTrack) == 0x10);
}
