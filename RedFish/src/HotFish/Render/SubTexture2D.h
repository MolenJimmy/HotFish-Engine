#pragma once
#include "HotFish/Render/Texture.h"
#include <glm/glm.hpp> 
namespace HotFish
{
	class SubTexture2D
	{
	public:
		SubTexture2D(const Ref<Texture2D>& texture, const glm::vec2& min, const glm::vec2& max);

		const Ref<Texture2D> GetTexture() { return m_Texture; }
		glm::vec2* GetTexCoords() { return m_TexCoords; }

		static Ref< SubTexture2D> CreateFromCoords(const Ref<Texture2D>& texture,  const glm::vec2& coord, const glm::vec2& cellSize ,const glm::vec2& spriteSize = {1.0f, 1.0f});

	private:
		Ref<Texture2D> m_Texture;
		glm::vec2 m_TexCoords[4];
	};

}