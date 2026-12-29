#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSTEvent.h"

namespace RE
{
	struct ChestsLooted
	{
	public:
		struct Event
		{
		public:
		};
		static_assert(std::is_empty_v<Event>);

		static BSTEventSource<Event>* GetEventSource();
		static void                   SendEvent();
	};
	static_assert(std::is_empty_v<ChestsLooted>);
}
