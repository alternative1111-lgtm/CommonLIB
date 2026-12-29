#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	template <class T>
	struct IBSTCreator
	{
	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~IBSTCreator();  // 00

	protected:
		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual T* CreateImpl() const = 0;  // 01

	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Destroy(const T* a_val) const = 0;  // 02

		[[nodiscard]] inline T* Create() const
		{
			return CreateImpl();
		}
	};
	static_assert(sizeof(IBSTCreator<void*>) == 0x8);
}
