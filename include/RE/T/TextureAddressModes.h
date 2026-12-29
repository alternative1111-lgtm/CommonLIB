#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	namespace BSGraphics
	{
		enum class TextureAddressMode
		{
			kClampSClampT = 0,
			kClampSWrapT = 1,
			kWrapSClampT = 2,
			kWrapSWrapT = 3
		};
	}
}
