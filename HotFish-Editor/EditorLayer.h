#pragma once
#include "HotFish.h"

namespace HotFish {

	class EditorLayer : public Layer
	{
	public:
		EditorLayer();
		virtual ~EditorLayer() = default;
		virtual void OnAttach() override;
		virtual void OnDetach() override;

		void OnUpdate(Timestep ts) override;
		virtual void OnImGuiRender() override;
		void OnEvent(Event& e) override;

	private:
		Ref<VertexArray> m_SquareVA;
		Ref<Shader> m_FlatColorShader;
		Ref<Framebuffer> m_FrameBuffer;

		OrthographicCameraController m_CameraController;

		Ref<Texture2D> m_CheckerboardTexture;
		Ref<Texture2D> m_House;
		Ref<Texture2D> m_SpriteSheet;
		Ref<SubTexture2D> m_TextureGlass;
		Ref<SubTexture2D> m_TextureGround;

		glm::vec4 m_SquareColor = { 0.2f, 0.3f, 0.8f, 1.0f };
		
		glm::vec2 m_ViewportSize = { 0.0f, 0.0f };
	};
}