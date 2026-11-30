#include "hfpch.h"
#include "Render.h"
#include "Shader.h"
#include "Platform/OpenGL/OpenGLShader.h"

namespace HotFish
{
	Ref<Shader> Shader::Create(const std::string& filepath)
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return std::make_shared<OpenGLShader>(filepath);

		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;
	}

	Ref<Shader> Shader::Create(const std::string& name, const std::string& VertexSrc, const std::string& FragmentSrc)
	{
		switch (Render::GetAPI())
		{
		case RenderAPI::API::None: HF_CORE_ASSERT(false, "RenderAPI::None is currently not supported!"); return nullptr;
		case RenderAPI::API::OpenGL: return std::make_shared<OpenGLShader>(name, VertexSrc, FragmentSrc);
		}

		HF_CORE_ASSERT(false, "Unknown RenderAPI!");
		return nullptr;

	}


	void ShaderLibrary::Add(const std::string& name, const Ref<Shader>& shader)
	{
		HF_CORE_ASSERT(!Exists(name), "Shader already exits!");
		m_Shaders[name] = shader;
	}


	void ShaderLibrary::Add(const Ref<Shader>& shader)
	{
		auto& name = shader->GetName();
		Add(name, shader);
	}


	Ref<Shader> ShaderLibrary::Load(const std::string& filepath)
	{
		auto shader = Shader::Create(filepath);
		Add(shader);
		return shader;
	}


	Ref<Shader> ShaderLibrary::Load(const std::string& name, const std::string& filepath)
	{
		auto shader = Shader::Create(filepath);
		Add(name, shader);
		return shader;
	}


	Ref<Shader> ShaderLibrary::Get(const std::string& name)
	{
		HF_CORE_ASSERT(Exists(name), "Shader not find!");
		return m_Shaders[name];
	}

	bool ShaderLibrary::Exists(const std::string& name) const
	{
		return m_Shaders.find(name) != m_Shaders.end();
	}
}