#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSFixedString.h"
#include "RE/B/BSIntrusiveRefCounted.h"

namespace RE
{
	class BSAnimationGraphChannel : public BSIntrusiveRefCounted
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSAnimationGraphChannel;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSAnimationGraphChannel();  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void PollChannelUpdateImpl(bool a_arg1) = 0;  // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ResetImpl() = 0;                         // 02

		// members
		std::uint32_t       pad0C;        // 0C
		const BSFixedString channelName;  // 10
		std::uint32_t       value;        // 18
		std::uint32_t       pad1C;        // 1C
	};
	static_assert(sizeof(BSAnimationGraphChannel) == 0x20);
}
