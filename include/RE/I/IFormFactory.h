#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/F/FormTypes.h"

namespace RE
{
	template <class T, FormType>
	class ConcreteFormFactory;

	enum class OBJECT_TYPE
	{
	};

	enum class OBJECT_CATEGORY_TYPE
	{
	};

	class IFormFactory
	{
	public:
		inline static constexpr auto RTTI = RTTI_IFormFactory;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~IFormFactory();  // 00

	protected:
		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual TESForm* CreateImpl() = 0;  // 01

	public:
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual const char*          GetFormName() const = 0;    // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual FormType             GetFormType() const = 0;    // 03
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual const char*          GetObjectName() const;      // 04 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual OBJECT_TYPE          GetObjectType() const;      // 05 - { return 106; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual OBJECT_CATEGORY_TYPE GetObjectCategory() const;  // 06 - { return 9; }

		static std::pair<IFormFactory**, bool> GetFormFactories();
		static IFormFactory*                   GetFormFactoryByType(FormType a_formType);

		template <class T>
		static ConcreteFormFactory<T, T::FORMTYPE>* GetConcreteFormFactoryByType();

		TESForm* Create();
	};
	static_assert(sizeof(IFormFactory) == 0x8);
}
