#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class GSysAllocBase
	{
	public:
		inline static constexpr auto RTTI = RTTI_GSysAllocBase;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~GSysAllocBase() = default;  // 00

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool InitHeapEngine([[maybe_unused]] const void* a_heapDesc) { return false; }  // 01
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void ShutdownHeapEngine() { return; }                                           // 02
	};
	static_assert(sizeof(GSysAllocBase) == 0x8);
}
