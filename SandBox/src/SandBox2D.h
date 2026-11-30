#pragma once
#include "HotFish.h"

class SandBox2D: public HotFish::Layer
{
public:
	SandBox2D();
	virtual ~SandBox2D() = default;
	virtual void OnAttach() override;
	virtual void OnDetach() override;

	void OnUpdate(HotFish::Timestep ts) override;
	virtual void OnImGuiRender() override;
	void OnEvent(HotFish::Event& e) override;

private:
	HotFish::Ref<HotFish::VertexArray> m_SquareVA;
	HotFish::Ref<HotFish::Shader> m_FlatColorShader;

	HotFish::OrthographicCameraController m_CameraController;

	HotFish::Ref<HotFish::Texture2D> m_CheckerboardTexture;
	HotFish::Ref<HotFish::Texture2D> m_House;
	HotFish::Ref<HotFish::Texture2D> m_SpriteSheet;
	HotFish::Ref<HotFish::SubTexture2D> m_TextureGlass;
	HotFish::Ref<HotFish::SubTexture2D> m_TextureGround;

	glm::vec4 m_SquareColor = { 0.2f, 0.3f, 0.8f, 1.0f};

	uint32_t m_MapWidth;
	uint32_t m_MapHeight;
	std::unordered_map<char, HotFish::Ref<HotFish::SubTexture2D>> m_MapTexture;
};