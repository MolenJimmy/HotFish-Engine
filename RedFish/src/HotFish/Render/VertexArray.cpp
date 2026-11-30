#include "hfpch.h"
#include "HotFish/Render/VertexArray.h"
#include "HotFish/Render/Render.h"
#include "Platform/OpenGL/OpenGLVertexArray.h"

namespace HotFish
{
	Ref<VertexArray> VertexArray::Create()
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return std::make_shared<OpenGLVertexArray>();

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	
	}
}