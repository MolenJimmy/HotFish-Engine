#pragma once
#include "RenderCommand.h"
#include "OrthographicCamera.h"
#include "Shader.h"

namespace HotFish 
{
	class Render
	{
	public:
		static void Init();
		static void OnWindowResize(uint32_t width, uint32_t heigth);

		static void BeginSence(const OrthographicCamera& camera);
		static void EndSence();

		static void Submit(Ref<Shader>& shader, Ref<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));

		inline static RenderAPI::API GetAPI() { return RenderAPI::GetAPI(); }

	private:
		struct SceneData
		{
			glm::mat4 ViewProjectionMatrix;
		};

		static SceneData* m_SceneData;
	};
}