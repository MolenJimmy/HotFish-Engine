#include "hfpch.h"
#include "Buffer.h"
#include "HotFish/Render/Render.h"

#include "Platform/OpenGL/OpenGLBuffer.h"

namespace HotFish
{
	Ref<VertexBuffer> VertexBuffer::Create(uint32_t size)
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return CreateRef<OpenGLVertexBuffer>(size);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}


	Ref<VertexBuffer> VertexBuffer::Create(float* vertices, uint32_t size)
	{
		switch(Render::GetAPI())
		{
			case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
			case RenderAPI::API::OpenGL: return CreateRef<OpenGLVertexBuffer>(vertices, size);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Ref<IndexBuffer> IndexBuffer::Create(uint32_t* indices, uint32_t count)
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return CreateRef<OpenGLIndexBuffer> (indices, count);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
}