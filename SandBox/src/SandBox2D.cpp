#include "SandBox2D.h"

#include "Platform/OpenGL/OpenGLShader.h"
#include <imgui.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

SandBox2D::SandBox2D():
	Layer("SandBox2D"), m_CameraController(1280.0f / 720.0f, true)
{
}

void SandBox2D::OnAttach()
{
	m_CheckerboardTexture = HotFish::Texture2D::Create("assert/textures/Checkerboard.png");
	m_House = HotFish::Texture2D::Create("assert/textures/House_Blue.png");
	m_SpriteSheet = HotFish::Texture2D::Create("assert/game/textures/Tilemap_Flat.png");
	m_TextureGlass = HotFish::SubTexture2D::CreateFromCoords(m_SpriteSheet, { 3, 0 }, { 64, 64 });
	m_TextureGround = HotFish::SubTexture2D::CreateFromCoords(m_SpriteSheet, { 3, 1 }, { 64, 64 }, {1 ,3});
}

void SandBox2D::OnDetach()
{

}

void SandBox2D::OnUpdate(HotFish::Timestep ts)
{
	HF_PROFILE_FUNCTION();

	m_CameraController.OnUpdate(ts);

	//Render
	HotFish::Render2D::ResetStats();
	{
		HF_PROFILE_SCOPE("Render Pre");
		HotFish::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
		HotFish::RenderCommand::Clear();
	}

	{
		HF_PROFILE_SCOPE("Render Draw");
		HotFish::Render2D::BeginScene(m_CameraController.GetCamera()); 
		//HotFish::Render2D::DrawRotatedQuad({ -1.0f, 0.0f }, { 0.8f, 0.8f }, glm::radians(-30.0f), { 0.8f, 0.2f, 0.3f, 1.0f });
		HotFish::Render2D::DrawQuad({ 0.0f, 0.0f, -0.1f }, { 10.0f, 10.0f }, m_CheckerboardTexture, 10.0f);
		HotFish::Render2D::DrawQuad({ 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f }, m_House, 1.0f);
		HotFish::Render2D::DrawQuad({ -1.0f, 0.0f}, { 0.8f, 0.8f }, { 0.8f, 0.2f, 0.3f, 1.0f });
		HotFish::Render2D::DrawQuad({ 0.5f, -0.5f}, { 0.5f, 0.75f }, { 0.2f, 0.3f, 0.8f, 1.0f });
		HotFish::Render2D::EndScene();

	}

}
 
void SandBox2D::OnImGuiRender() 
{
	ImGui::Begin("Settings");
	auto stats = HotFish::Render2D::GetStats();
	ImGui::Text("Render2D Stats:");
	ImGui::Text("Draw Calls: %d", stats.DrawCalls);
	ImGui::Text("Quads: %d", stats.QuadCount);
	ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
	ImGui::Text("Indices: %d", stats.GetTotalIndexCount());

	ImGui::ColorEdit4("Square Color", glm::value_ptr(m_SquareColor));

	ImGui::End();

}

void SandBox2D::OnEvent(HotFish::Event& e)
{
	m_CameraController.OnEvent(e);
}
