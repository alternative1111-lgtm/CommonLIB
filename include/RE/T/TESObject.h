#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/T/TESForm.h"

namespace RE
{
	class NiAVObject;
	class TESObjectREFR;

	class TESObject : public TESForm
	{
	public:
		inline static constexpr auto RTTI = RTTI_TESObject;

		struct ChangeFlags
		{
			enum ChangeFlag : std::uint32_t
			{
				kObjectValue = 1 << 1,
				kObjectFullName = 1 << 2
			};
		};

		~TESObject() override;  // 00

		// override (TESForm)
		bool                        IsObject() const override;     // 28 - { return true; }
		[[nodiscard]] std::uint32_t GetRefCount() const override;  // 2D - { return 0; }

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        Unk_3B(void);                                // 3B - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        IsBoundAnimObject();                         // 3C - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual TESWaterForm* GetWaterType() const;                        // 3D - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		[[nodiscard]] virtual bool          IsAutoCalc() const;                          // 3E - { return false; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        SetAutoCalc(bool a_autoCalc);                // 3F - { return; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiAVObject*                 Clone3D(TESObjectREFR* a_ref, bool a_arg3);  // 40 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void                        UnClone3D(TESObjectREFR* a_ref);             // 41
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        IsMarker();                                  // 42
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        IsOcclusionMarker();                         // 43 - { return formType == FormType::Static && this == Plane/Room/PortalMarker; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual bool                        ReplaceModel();                              // 44
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t               IncRef();                                    // 45 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t               DecRef();                                    // 46 - { return 0; }
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual NiAVObject*                 LoadGraphics(TESObjectREFR* a_ref);          // 47
	};
	static_assert(sizeof(TESObject) == 0x20);
}
