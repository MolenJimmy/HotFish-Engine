#include <HotFish.h>
#include <HotFish/Core/EntryPoint.h>

#include <glm/gtc/matrix_transform.hpp>
#include "Platform/OpenGL/OpenGLShader.h"
#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>

#include "HotFish/Render/Shader.h"
#include "EditorLayer.h"	

class ExampleLayer: public HotFish::Layer
{
public:
	ExampleLayer():
		Layer("Example"), m_CameraController(1280.0f / 720.0f),m_SquarePosition(0.0f)
	{
		m_VertexArray = HotFish::VertexArray::Create();

		float vertices[3 * 7] = {
			-0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
			 0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
			 0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
		};

		HotFish::Ref<HotFish::VertexBuffer> m_VertexBuffer;
		m_VertexBuffer = HotFish::VertexBuffer::Create(vertices, sizeof(vertices));

		HotFish::BufferLayout layout = {
			{ "a_Position", HotFish::ShaderDataType::Float3 },
			{"a_Color", HotFish::ShaderDataType::Float4},
		};
		m_VertexBuffer->SetLayout(layout);
		m_VertexArray->AddVertexBuffer(m_VertexBuffer);

		uint32_t indices[3] = { 0, 1, 2 };
		HotFish::Ref<HotFish::IndexBuffer> m_IndexBuffer;
		m_IndexBuffer = HotFish::IndexBuffer::Create(indices, sizeof(indices) / sizeof(uint32_t));
		m_VertexArray->SetIndexBuffer(m_IndexBuffer);


		m_SquareVA = HotFish::VertexArray::Create();
		float squareVertices[5 * 4] = {
			-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
			 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
			 0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
			-0.5f,  0.5f, 0.0f, 0.0f, 1.0f,
		};
		HotFish::Ref<HotFish::VertexBuffer> squareVB;
		squareVB = HotFish::VertexBuffer::Create(squareVertices, sizeof(squareVertices));
		squareVB->SetLayout({ 
			{ "a_Position", HotFish::ShaderDataType::Float3 },
			{ "a_TexCoord", HotFish::ShaderDataType::Float2 }
			});
		m_SquareVA->AddVertexBuffer(squareVB);

		uint32_t squareIndices[6] = { 0, 1, 2 ,2 , 3, 0 };
		HotFish::Ref<HotFish::IndexBuffer> squareIB;
		squareIB = HotFish::IndexBuffer::Create(squareIndices, sizeof(squareIndices) / sizeof(uint32_t));
		m_SquareVA->SetIndexBuffer(squareIB);


		std::string VertexSrc = R"(
		#version 330 core
		layout(location = 0) in vec3 a_Position;
		layout(location = 1) in vec4 a_Color;

		uniform mat4 u_ViewProjection;
		uniform mat4 u_Transform;

		out vec3 v_Position;
		out vec4 v_Color;

		void main()
		{
			v_Position = a_Position;
			v_Color = a_Color;
			gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
		}
		)";

		std::string FragmentSrc = R"(
		#version 330 core
		layout(location = 0) out vec4 color;

		in vec3 v_Position;
		in vec4 v_Color;

		void main()
		{
			color = vec4(v_Position * 0.5 + 0.5, 1.0);
			color = v_Color;
		}
		)";

		m_Shader = HotFish::Shader::Create("VertexPosColor", VertexSrc, FragmentSrc);

		std::string blueVertexSrc = R"(
		#version 330 core
		layout(location = 0) in vec3 a_Position;

		uniform mat4 u_ViewProjection;
		uniform mat4 u_Transform;

		out vec3 v_Position;

		void main()
		{
			v_Position = a_Position;
			gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
		}
		)";

		std::string flatColorFragmentSrc = R"(
		#version 330 core
		layout(location = 0) out vec4 color;

		in vec3 v_Position;

		uniform vec3 u_Color;

		void main()
		{
			color = vec4(u_Color, 1.0);
		}
		)";

		m_flatColorShader = HotFish::Shader::Create("FlatColor", blueVertexSrc, flatColorFragmentSrc);

		auto textureShader = m_ShaderLibrary.Load("assert/shaders/Texture.glsl");

		m_Texture = HotFish::Texture2D::Create("assert/textures/Checkerboard.png");
		m_Texture2 = HotFish::Texture2D::Create("assert/textures/House_Blue.png");

		std::dynamic_pointer_cast<HotFish::OpenGLShader> (textureShader)->Bind();
		std::dynamic_pointer_cast<HotFish::OpenGLShader> (textureShader)->UploadUniformInt("u_Texture", 0);
	}

	void OnUpdate(HotFish::Timestep ts) override
	{
		HotFish::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
		HotFish::RenderCommand::Clear();

		m_CameraController.OnUpdate(ts);

		HotFish::Render::BeginSence(m_CameraController.GetCamera());

		glm::mat4 transform = glm::translate(glm::mat4(1.0f), m_SquarePosition);

		glm::mat4 scale = glm::scale(glm::mat4(1.0f), glm::vec3(0.1f));

		glm::vec4 redColor(0.8f, 0.2f, 0.3f, 1.0f);
		glm::vec4 blueColor(0.2f, 0.3f, 0.8f, 1.0f);

		std::dynamic_pointer_cast<HotFish::OpenGLShader> (m_flatColorShader)->Bind();
		std::dynamic_pointer_cast<HotFish::OpenGLShader> (m_flatColorShader)->UploadUniformFloat3("u_Color", m_SquareColor);
		for (int y = 0; y < 20; y++)
		{
			for (int x = 0; x < 20; x++)
			{
				glm::vec3 pos(x * 0.11f, y * 0.11f, 0.0f);
				glm::mat4 transform = glm::translate(glm::mat4(1.0f), pos) * scale;
				HotFish::Render::Submit(m_flatColorShader, m_SquareVA, transform);
			}
		}

		auto textureShader = m_ShaderLibrary.Get("Texture");
		m_Texture->Bind();
		HotFish::Render::Submit(textureShader, m_SquareVA, glm::scale(glm::mat4(1.0f), glm::vec3(1.5f)));
		m_Texture2->Bind();
		HotFish::Render::Submit(textureShader, m_SquareVA, glm::scale(glm::mat4(1.0f), glm::vec3(1.5f)));

		//HotFish::Render::Submit(m_Shader, m_VertexArray);

		HotFish::Render::EndSence();
	}

	virtual void OnImGuiRender() override
	{
		ImGui::Begin("Settings");
		ImGui::ColorEdit3("Square Color", glm::value_ptr(m_SquareColor));
		ImGui::End();
	}

	void OnEvent(HotFish::Event& e) override
	{
		m_CameraController.OnEvent(e);

	}

private:
	HotFish::ShaderLibrary m_ShaderLibrary;
	HotFish::Ref<HotFish::Shader> m_Shader;
	HotFish::Ref<HotFish::VertexArray> m_VertexArray;
	HotFish::Ref<HotFish::Shader> m_flatColorShader;
	HotFish::Ref<HotFish::VertexArray> m_SquareVA;
	HotFish::Ref<HotFish::Texture2D> m_Texture;
	HotFish::Ref<HotFish::Texture2D> m_Texture2;

	HotFish::OrthographicCameraController m_CameraController;

	glm::vec3 m_SquarePosition;
	float m_SquareMoveSpeed = 1.0f;

	glm::vec3 m_SquareColor = { 0.2f, 0.3f, 0.8f };

};

namespace HotFish
{
	class HotFishEditor : public Application {
	public:
		HotFishEditor():
			Application("HotFish Editor")
		{
			PushLayer(new EditorLayer());

		}
		~HotFishEditor()
		{
		}
	};

	Application* CreateApplication()
	{
		return new HotFishEditor();
	}
}