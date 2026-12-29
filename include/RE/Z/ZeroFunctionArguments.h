#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/I/IFunctionArguments.h"

namespace RE
{
	namespace BSScript
	{
		class ZeroFunctionArguments : public IFunctionArguments
		{
		public:
			inline static constexpr auto RTTI = RTTI_BSScript__ZeroFunctionArguments;

			// override (IFunctionArguments)
			bool operator()(BSScrapArray<Variable>& a_dst) const override;  // 01
		};
		static_assert(sizeof(ZeroFunctionArguments) == 0x8);
	}
}
