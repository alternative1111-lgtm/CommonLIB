#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class BGSPerkEntry;

	class PerkEntryVisitor
	{
	public:
		inline static constexpr auto RTTI = RTTI_PerkEntryVisitor;

		enum class ReturnType
		{
			kBreak,
			kContinue
		};

		// TODO(ABI): Preserve Windows x64 layout and audit MSVC vs Itanium ABI vtable layout.
		virtual ReturnType Visit(BGSPerkEntry* a_perkEntry) = 0;  // 00
	};
}
