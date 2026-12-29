#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	namespace BSResource
	{
		struct FileID
		{
		public:
			// members
			std::uint32_t file;    // 0
			char          ext[4];  // 0
		};
		static_assert(sizeof(FileID) == 0x8);
	}
}
