#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	template <class T>
	class DoNothingUnhandledPolicy
	{
	public:
		DoNothingUnhandledPolicy() = default;
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~DoNothingUnhandledPolicy() = default;  // 00
	};
	static_assert(sizeof(DoNothingUnhandledPolicy<void*>) == 0x8);
}
