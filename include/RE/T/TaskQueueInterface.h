#pragma once

/// Ported by patcher.py: Android ARM64; Windows layout preserved.

namespace RE
{
	class TaskQueueInterface
	{
	public:
		static TaskQueueInterface* GetSingleton();
	};
	//static_assert(sizeof(TaskQueueInterface) == 0x);
}
