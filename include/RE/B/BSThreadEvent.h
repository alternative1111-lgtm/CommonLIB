#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	struct BSThreadEvent
	{
		static void InitSDM()
		{
			using func_t = decltype(&BSThreadEvent::InitSDM);
			REL::Relocation<func_t> func{ REL::ID(68449) };
			return func();
		}
	};
}
