#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/S/StreamBase.h"

namespace RE
{
	namespace BSResource
	{
		class AsyncStream : public StreamBase
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSResource__AsyncStream;

			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual ~AsyncStream() = default;  // 00

			// add
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_05(void);  // 05
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_06(void);  // 06
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_07(void);  // 07
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_08(void);  // 08
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_09(void);  // 09
			// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
			virtual void Unk_0A(void);  // 0A

			// members
			std::uint32_t minPacketSize;  // 10
			std::uint32_t pad14;          // 14
		};
		static_assert(sizeof(AsyncStream) == 0x18);
	}
}
