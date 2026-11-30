#include"hfpch.h"
#include"WindowsWindow.h"
#include "HotFish/Event/ApplicationEvent.h"
#include "HotFish/Event/KeyEvent.h"
#include "HotFish/Event/MouseEvent.h"


namespace HotFish
{
	static bool s_GLFWInitialized = false;

	static void GLFWErrorCallBack(int error, const char* description)
	{
		HF_CORE_ERROR("GLFW Error{0}:{1}", error, description);
	}

	Ref<Window> Window::Create(const WindowProps& props)
	{
		return CreateRef<WindowsWindow>(props);
	}

	WindowsWindow::WindowsWindow(const WindowProps& props) 
	{
		HF_PROFILE_FUNCTION();
		Init(props);
	}

	WindowsWindow::~WindowsWindow() 
	{
		HF_PROFILE_FUNCTION();
		Shutdown();
	}

	void WindowsWindow::Init(const WindowProps& props)
	{
		HF_PROFILE_FUNCTION();
		m_Data.Title = props.Title;
		m_Data.Width = props.Width;
		m_Data.Height = props.Height;

		HF_CORE_INFO("Creating Window {0} ({1},{2}).", props.Title, props.Width, props.Height);

		if (!s_GLFWInitialized) 
		{
			//TODO: glfwTerminate on system shutdown
			int success = glfwInit();
			HF_CORE_ASSERT(success, "Could not initialize GLFW!");
			glfwSetErrorCallback(GLFWErrorCallBack);
			s_GLFWInitialized = true;
		}

		m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
		m_Context = GraphicContext::Create(m_Window);
		m_Context->Init();
		glViewport(0, 0, (int)props.Width, (int)props.Height);
		glfwSetWindowUserPointer(m_Window, &m_Data);
		SetVSync(true);

		//Set GLFW callback
		glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int heigth)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				data.Width = width;
				data.Height = heigth;
				WindowResizeEvent event(width, heigth);
				data.EventCallback(event);
			});

		glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				WindowCloseEvent event;
				data.EventCallback(event);
			});

		glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				switch(action)
				{
					case GLFW_PRESS:
					{
						KeyPressedEvent event(key, 0, mods);
						data.EventCallback(event);
						break;
					}
					case GLFW_RELEASE:
					{
						KeyReleasedEvent event(key, mods);
						data.EventCallback(event);
						break;
					}
					case GLFW_REPEAT:
					{
						KeyPressedEvent event(key, 1, mods);
						data.EventCallback(event);
						break;
					}
				}

			});

		glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int character)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				KeyTypedEvent event(character);
				data.EventCallback(event);

			});
		
		glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mode)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				switch(action)
				{
					case GLFW_PRESS:
					{
						MouseButtonPressedEvent event(button);
						data.EventCallback(event);
						break;
					}
					case GLFW_RELEASE:
					{
						MouseButtonReleasedEvent event(button);
						data.EventCallback(event);
						break;
					}
				}
			});

		glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset) 
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				MouseScrolledEvent event((float)xOffset, (float)yOffset);
				data.EventCallback(event);
			});

		glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
			{
				WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
				MouseMovedEvent event((float)xPos, (float)yPos);
				data.EventCallback(event);
			});
	}


	void WindowsWindow::Shutdown()
	{
		HF_PROFILE_FUNCTION();

		glfwDestroyWindow(m_Window);
	}

	void WindowsWindow::OnUpdate()
	{
		HF_PROFILE_FUNCTION();

		glfwPollEvents();
		m_Context->SwapBuffer();
	}


	void WindowsWindow::SetVSync(bool enabled)
	{
		HF_PROFILE_FUNCTION();

		if (enabled)
			glfwSwapInterval(1);
		else
			glfwSwapInterval(0);

		m_Data.VSync = enabled;
	}

	bool WindowsWindow::IsVSync() const
	{
		return m_Data.VSync;
	}

}