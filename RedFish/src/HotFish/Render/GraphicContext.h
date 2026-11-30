#pragma once
#include "hfpch.h"

namespace HotFish
{
	class GraphicContext
	{
	public:
		virtual void Init() = 0;
		virtual void SwapBuffer() = 0;

		static GraphicContext* Create(void* window);
	};
}