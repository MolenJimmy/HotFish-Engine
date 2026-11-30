#include "hfpch.h"
#include "Render.h"
#include "Platform/OpenGL/OpenGLShader.h"
#include "Render2D.h"

namespace HotFish
{
	Render::SceneData* Render::m_SceneData = new Render::SceneData;

	void Render::Init()
	{
		HF_PROFILE_FUNCTION();

		RenderCommand::Init();
		Render2D::Init();
	}


	void Render::OnWindowResize(uint32_t width, uint32_t heigth)
	{
		RenderCommand::SetViewPort(0, 0, width, heigth);
	}


	void Render::BeginSence(const OrthographicCamera& camera)
	{
		m_SceneData->ViewProjectionMatrix = camera.GetViewProjectionMatrix();
	}


	void Render::EndSence()
	{

	}


	void Render::Submit(Ref<Shader>& shader, Ref<VertexArray>& vertexArray, const glm::mat4& transform)
	{
		shader->Bind();
		std::dynamic_pointer_cast<OpenGLShader>(shader)->UploadUniformMat4("u_ViewProjection", m_SceneData->ViewProjectionMatrix);
		std::dynamic_pointer_cast<OpenGLShader>(shader)->UploadUniformMat4("u_Transform", transform);

		vertexArray->Bind();
		RenderCommand::DrawIndexed(vertexArray);
	}
}