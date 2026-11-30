#include "hfpch.h"
#include "Texture.h"
#include "HotFish/Render/Render.h"
#include "Platform/OpenGL/OpenGLTexture.h"

namespace HotFish
{
	Ref<Texture2D> Texture2D::Create(uint32_t width, uint32_t heigth)
	{
		switch (Render::GetAPI())
		{
			case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
			case RenderAPI::API::OpenGL: return CreateRef<OpenGLTexture2D>(width, heigth);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
	Ref<Texture2D> Texture2D::Create(const std::string& path)
	{
		switch (Render::GetAPI())
		{
			case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
			case RenderAPI::API::OpenGL: return CreateRef<OpenGLTexture2D>(path);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
}