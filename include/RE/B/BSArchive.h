#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

#include "RE/B/BSArchiveHeader.h"

namespace RE
{
	struct BSDirectoryEntry;

	class BSArchive : public BSArchiveHeader
	{
	public:
		// members
		std::uint32_t     pad24;        // 24
		BSDirectoryEntry* directories;  // 28
	};
	static_assert(sizeof(BSArchive) == 0x30);
}
