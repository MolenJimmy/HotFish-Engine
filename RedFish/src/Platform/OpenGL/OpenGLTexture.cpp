#include "hfpch.h"
#include "OpenGLTexture.h"

#include "stb_image.h"

namespace HotFish
{
	OpenGLTexture2D::OpenGLTexture2D(uint32_t width, uint32_t heigth):
		m_Width(width), m_Heigth(heigth)
	{
		HF_PROFILE_FUNCTION();

		m_InternalFormat = GL_RGB8;
		m_DataFormat = GL_RGB;

		glCreateTextures(GL_TEXTURE_2D, 1, &m_RenderID);
		glTextureStorage2D(m_RenderID, 1, m_InternalFormat, m_Width, m_Heigth);

		glTextureParameteri(m_RenderID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTextureParameteri(m_RenderID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		glTextureParameteri(m_RenderID, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTextureParameteri(m_RenderID, GL_TEXTURE_WRAP_T, GL_REPEAT);

	}


	OpenGLTexture2D::OpenGLTexture2D(const std::string& path):
		m_Path(path)
	{
		HF_PROFILE_FUNCTION();

		int width, heigth, channels;
		stbi_set_flip_vertically_on_load(1);
		stbi_uc* data = nullptr;
		{
			HF_PROFILE_SCOPE("stbi_load - OpenGLTexture2D::OpenGLTexture2D(const std::string&)");
			data = stbi_load(path.c_str(), &width, &heigth, &channels, 0);
		}
		HF_CORE_ASSERT(data, "Failed to load image!");
		m_Width = width;
		m_Heigth = heigth;

		GLenum internalFormat = 0, dataFormat = 0;
		if (channels == 3)
		{
			internalFormat = GL_RGB8;
			dataFormat = GL_RGB;
		}
		else if (channels == 4)
		{
			internalFormat = GL_RGBA8;
			dataFormat = GL_RGBA;
		}

		m_InternalFormat = internalFormat;
		m_DataFormat = dataFormat;

		HF_CORE_ASSERT(internalFormat & dataFormat, "Format not supported!");

		glCreateTextures(GL_TEXTURE_2D, 1, &m_RenderID);
		glTextureStorage2D(m_RenderID, 1, internalFormat, m_Width, m_Heigth);

		glTextureParameteri(m_RenderID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTextureParameteri(m_RenderID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		glTextureParameteri(m_RenderID, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTextureParameteri(m_RenderID, GL_TEXTURE_WRAP_T, GL_REPEAT);

		glTextureSubImage2D(m_RenderID, 0, 0, 0, m_Width, m_Heigth, dataFormat, GL_UNSIGNED_BYTE, data);

		stbi_image_free(data);
	}

	OpenGLTexture2D::~OpenGLTexture2D()
	{
		HF_PROFILE_FUNCTION();

		glDeleteTextures(1, &m_RenderID);
	}

	void OpenGLTexture2D::SetData(void* data, uint32_t size)
	{
		HF_PROFILE_FUNCTION();

		uint32_t bpp = m_DataFormat == GL_RGBA ? 4 : 3;
		HF_CORE_ASSERT(size == m_Width * m_Heigth * bpp, "Data must be entire texture!");
		glTextureSubImage2D(m_RenderID, 0, 0, 0, m_Width, m_Heigth, m_DataFormat, GL_UNSIGNED_BYTE, data);

	}

	void OpenGLTexture2D::Bind(uint32_t slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, m_RenderID);
	}

}