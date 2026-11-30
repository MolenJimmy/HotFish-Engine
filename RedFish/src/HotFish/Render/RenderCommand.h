#pragma once

#include "RenderAPI.h"

namespace HotFish
{
	class RenderCommand
	{
	public:
		inline static void Init()
		{
			s_RenderAPI->Init();
		}

		inline static void SetViewPort(uint32_t x, uint32_t y, uint32_t width, uint32_t heigth)
		{
			s_RenderAPI->SetViewPort(x, y, width, heigth);;
		}

		inline static void SetClearColor(const glm::vec4& color)
		{
			s_RenderAPI->SetClearColor(color);
		}
		inline static void Clear()
		{
			s_RenderAPI->Clear();
		}

		inline static void DrawIndexed(const Ref<VertexArray>& vertexArray, uint32_t indexCount = 0)
		{
			s_RenderAPI->DrawIndexed(vertexArray, indexCount);
		}
	private:
		static RenderAPI* s_RenderAPI;
	};
}
