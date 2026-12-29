#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/N/NiFile.h"

namespace RE
{
	class BSFile : public NiFile
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSFile;

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ~BSFile();  // 00

		// override (NiFile)
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void          seek(std::int32_t a_numBytes) override;                     // 02
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void          set_endian_swap(bool a_doSwap) override;                    // 05
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void          seek(std::int32_t a_offset, std::int32_t a_from) override;  // 06
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual std::uint32_t size() const override;                                      // 07

		// add
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_08(void);  // 08
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_09(void);  // 09
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0A(void);  // 0A
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0B(void);  // 0B
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0C(void);  // 0C
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0D(void);  // 0D
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0E(void);  // 0E
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_0F(void);  // 0F
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_10(void);  // 10
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_11(void);  // 11
		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual void Unk_12(void);  // 12

		// members
		bool          useAuxBuffer;                // 048
		std::uint8_t  pad049;                      // 049
		std::uint16_t pad04A;                      // 04A
		std::uint32_t pad04C;                      // 04C
		char*         auxBuffer;                   // 050
		std::int32_t  auxTrueFilePos;              // 058
		std::uint32_t auxBufferMinIndex;           // 05C
		std::uint32_t auxBufferMaxIndex;           // 060
		char          fileName[WinAPI::MAX_PATH];  // 064
		std::uint32_t result;                      // 168
		std::uint32_t ioSize;                      // 16C
		std::uint32_t trueFilePos;                 // 170
		std::uint32_t fileSize;                    // 174
		bool          virtualAlloc;                // 178
		std::uint8_t  unk179;                      // 179
		std::uint16_t unk17A;                      // 17A
	};
	static_assert(sizeof(BSFile) == 0x180);
}
