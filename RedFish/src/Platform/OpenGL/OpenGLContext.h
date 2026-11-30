#pragma once
#include "HotFish/Render/GraphicContext.h"

struct GLFWwindow;

namespace HotFish
{
	class OpenGLContext : public GraphicContext
	{
	public:
		OpenGLContext(GLFWwindow* windowHandle);

		virtual void Init() override;
		virtual void SwapBuffer() override;
	private:
		GLFWwindow* m_WindowHandle;
	};
}
