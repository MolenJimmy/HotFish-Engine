#include "EditorLayer.h"

#include "Platform/OpenGL/OpenGLShader.h"
#include <imgui.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace HotFish {

	EditorLayer::EditorLayer() :
		Layer("EditorLayer"), m_CameraController(1280.0f / 720.0f, true)
	{
	}

	void EditorLayer::OnAttach()
	{
		m_CheckerboardTexture = Texture2D::Create("assert/textures/Checkerboard.png");
		m_House = Texture2D::Create("assert/textures/House_Blue.png");
		m_SpriteSheet = Texture2D::Create("assert/game/textures/Tilemap_Flat.png");
		m_TextureGlass = SubTexture2D::CreateFromCoords(m_SpriteSheet, { 3, 0 }, { 64, 64 });
		m_TextureGround = SubTexture2D::CreateFromCoords(m_SpriteSheet, { 3, 1 }, { 64, 64 }, { 1 ,3 });

		FramebufferSpecification fbSpec;
		fbSpec.Width = 1280;
		fbSpec.Height = 720;
		m_FrameBuffer = Framebuffer::Create(fbSpec);

	}

	void EditorLayer::OnDetach()
	{

	}

	void EditorLayer::OnUpdate(Timestep ts)
	{
		HF_PROFILE_FUNCTION();

		m_CameraController.OnUpdate(ts);

		//Render
		Render2D::ResetStats();
		{
			// 更新画布spec.Width和spec.Height
			auto& spec = m_FrameBuffer->GetSpecification();
			if (m_ViewportSize.x > 0.0f && m_ViewportSize.y > 0.0f
				&& ((uint32_t)m_ViewportSize.x != spec.Width || (uint32_t)m_ViewportSize.y != spec.Height))
			{
				m_FrameBuffer->Resize((uint32_t)m_ViewportSize.x, (uint32_t)m_ViewportSize.y);
			}

			HF_PROFILE_SCOPE("Render Pre");
			m_FrameBuffer->Bind();
			RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
			RenderCommand::Clear();
		}

		{
			HF_PROFILE_SCOPE("Render Draw");
			Render2D::BeginScene(m_CameraController.GetCamera());
			//Render2D::DrawRotatedQuad({ -1.0f, 0.0f }, { 0.8f, 0.8f }, glm::radians(-30.0f), { 0.8f, 0.2f, 0.3f, 1.0f });
			Render2D::DrawQuad({ 0.0f, 0.0f, -0.1f }, { 10.0f, 10.0f }, m_CheckerboardTexture, 10.0f);
			Render2D::DrawQuad({ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f }, m_House, 1.0f);
			Render2D::DrawQuad({ -1.0f, 0.0f }, { 0.8f, 0.8f }, { 0.8f, 0.2f, 0.3f, 1.0f });
			Render2D::DrawQuad({ 0.5f, -0.5f }, { 0.5f, 0.75f }, { 0.2f, 0.3f, 0.8f, 1.0f });
			Render2D::EndScene();

			m_FrameBuffer->Unbind();
		}

	}

	void EditorLayer::OnImGuiRender()
	{
		static bool dockingEnable = true;
		if (dockingEnable)
		{
			// ---- DockSpace（自包含实现，不依赖 imgui_demo 内部函数）----
			static bool dockspaceOpen = true;
			static ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;

			// 检查 docking 是否启用
			if ((ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_DockingEnable) == 0)
			{
				ImGui::Begin("Docking Disabled");
				ImGui::Text("请在 ImGuiLayer 中启用 io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;");
				ImGui::End();
				return;
			}

			// 全屏停靠窗口：占满主视口，作为 dock 容器
			ImGuiViewport* viewport = ImGui::GetMainViewport();
			ImGui::SetNextWindowPos(viewport->WorkPos);
			ImGui::SetNextWindowSize(viewport->WorkSize);
			ImGui::SetNextWindowViewport(viewport->ID);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
			ImGui::Begin("##DockSpace", &dockspaceOpen,
				ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking
				| ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse
				| ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove
				| ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus);
			ImGui::PopStyleVar(3);

			// 提交 dock space（同一个 ID 每帧只能调用一次）
			ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
			ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);

			// 菜单栏
			if (ImGui::BeginMenuBar())
			{
				if (ImGui::BeginMenu("File"))
				{
					if (ImGui::MenuItem("Exit")) Application::Get().Close();
					ImGui::EndMenu();
				}
				ImGui::EndMenuBar();
			}
			ImGui::End();
		}


		ImGui::Begin("Settings");
		auto stats = Render2D::GetStats();
		ImGui::Text("Render2D Stats:");
		ImGui::Text("Draw Calls: %d", stats.DrawCalls);
		ImGui::Text("Quads: %d", stats.QuadCount);
		ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
		ImGui::Text("Indices: %d", stats.GetTotalIndexCount());

		ImGui::ColorEdit4("Square Color", glm::value_ptr(m_SquareColor));
		ImGui::End();

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
		ImGui::Begin("Viewport");
		ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
		// 更新画板（m_ViewportSize记录画板大小，viewportPanelSize实时画板大小）
		if (viewportPanelSize.x > 0.0f && viewportPanelSize.y > 0.0f
			&& m_ViewportSize != *((glm::vec2*)&viewportPanelSize))
		{
			m_ViewportSize = { viewportPanelSize.x ,viewportPanelSize.y };
			m_CameraController.OnResize(viewportPanelSize.x, viewportPanelSize.y);
		}

		uint32_t textureID = m_FrameBuffer->GetColorAttachment();
		ImGui::Image((void*)(intptr_t)textureID, ImVec2{ viewportPanelSize.x ,viewportPanelSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });
		ImGui::End();
		ImGui::PopStyleVar();

	}

	void EditorLayer::OnEvent(Event& e)
	{
		m_CameraController.OnEvent(e);
	}

}
