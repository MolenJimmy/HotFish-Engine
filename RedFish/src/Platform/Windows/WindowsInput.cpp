#include "hfpch.h"
#include "HotFish/Core/Input.h"
#include "Platform/Windows/WindowsInput.h"
#include "HotFish/Core/Application.h"
#include <GLFW/glfw3.h>

namespace HotFish
{
	Input* Input::s_Instance = new WindowsInput();

	bool WindowsInput::isKeyPressedImpl(int keycode)
	{
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetKey(window, keycode);

		return state == GLFW_PRESS || state == GLFW_REPEAT;
	}

	bool WindowsInput::isMouseButtonPressedImpl(int button)
	{
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetMouseButton(window, button);

		return state == GLFW_PRESS;
	}
	std::pair<float, float> WindowsInput::GetMousePositionImpl()
	{
		auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		double posx, posy;
		glfwGetCursorPos(window, &posx, &posy);
		return { (float)posx,(float)posy };
	}
}