#pragma once
#include "HotFish/Core/Core.h"
#include "HotFish/Event/Event.h"
#include "LayerStack.h"
#include "Window.h"
#include "HotFish/Event/ApplicationEvent.h"

#include "HotFish/ImGUI/ImGuiLayer.h"

#include "HotFish/Core/Timesteps.h"
#include "HotFish/Render/Shader.h"
#include "HotFish/Render/VertexArray.h"


namespace HotFish
{
	class Application
	{
	public:
		Application(const std::string& name = "HotFish Engine");
		virtual ~Application();

		void Run();

		void OnEvent(Event& e);

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* overlay);

		inline Window& GetWindow() { return *m_Window; }
		inline static Application& Get() { return *s_Instance; }

		void Close();


	private:
		bool OnWindowClose(WindowCloseEvent& e);
		bool OnWindowResize(WindowResizeEvent& e);

		Ref<Window> m_Window;
		ImGuiLayer* m_ImGuiLayer;
		LayerStack m_LayerStack;
		bool m_Running = true;
		bool m_Minimized = false;

		std::shared_ptr<Shader> m_Shader;
		std::shared_ptr<VertexArray> m_VertexArray;

		float m_LastFrameTime = 0.0f;

		static Application* s_Instance;

	};

	// To be defined in client
	Application* CreateApplication();
}
