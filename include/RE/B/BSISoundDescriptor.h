#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BSISoundDescriptor
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSISoundDescriptor;

		class BSIPlaybackCharacteristics
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSISoundDescriptor__BSIPlaybackCharacteristics;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~BSIPlaybackCharacteristics();  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint8_t  GetFrequencyShift() = 0;     // 01
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint8_t  GetFrequencyVariance() = 0;  // 02
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint8_t  GetPriority() = 0;           // 03
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint16_t GetStaticAttenuation() = 0;  // 04
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual std::uint8_t  GetDBVariance() = 0;         // 05
		};
		static_assert(sizeof(BSIPlaybackCharacteristics) == 0x8);

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSISoundDescriptor();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_01(void) = 0;  // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_02(void) = 0;  // 02
	};
	static_assert(sizeof(BSISoundDescriptor) == 0x8);
}
