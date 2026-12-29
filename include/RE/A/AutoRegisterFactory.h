#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	// auto registers the factory with the manager
	template <class Parent, class Manager>
	class AutoRegisterFactory : public Parent
	{
	public:
		static_assert(sizeof(AutoRegisterFactory) == 0x8);
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~AutoRegisterFactory();  // 00
	};
}
