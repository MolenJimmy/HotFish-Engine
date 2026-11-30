#include "hfpch.h"

#include "HotFish/Render/Render.h"
#include "HotFish/Render/Framebuffer.h"
#include "Platform/OpenGL/OpenGLFramebuffer.h"

namespace HotFish
{
	Ref<Framebuffer> Framebuffer::Create(const FramebufferSpecification& spec)
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return std::make_shared<OpenGLFramebuffer>(spec);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}
}