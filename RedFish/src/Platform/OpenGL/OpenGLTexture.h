#pragma once
#include "HotFish/Render/Texture.h"
#include <glad/glad.h>

namespace HotFish
{
	class OpenGLTexture2D: public Texture2D
	{
	public:
		OpenGLTexture2D(uint32_t width, uint32_t heigth);
		OpenGLTexture2D(const std::string& path);
		~OpenGLTexture2D();

		virtual uint32_t GetWidth() const override { return m_Width; }
		virtual uint32_t GetHeigth() const override { return m_Heigth; }
		virtual uint32_t GetRenderID() const override { return m_RenderID; }

		virtual void SetData(void* data, uint32_t size) override;

		virtual void Bind(uint32_t slot = 0) const override;

		virtual bool operator==(const Texture& other) const override
		{
			return m_RenderID == ((OpenGLTexture2D&)other).m_RenderID;
		}

	private:
		std::string m_Path;
		uint32_t m_Width, m_Heigth;
		uint32_t m_RenderID;
		GLenum m_InternalFormat, m_DataFormat;
	};

}