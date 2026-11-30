#pragma once
#include <string>
#include "HotFish/Core/Core.h"

namespace HotFish
{
	class Texture
	{
	public:
		~Texture() = default;
		virtual uint32_t GetWidth() const = 0;
		virtual uint32_t GetHeigth() const = 0;
		virtual uint32_t GetRenderID() const = 0;

		virtual void SetData(void* data, uint32_t size) = 0;

		virtual void Bind(uint32_t slot = 0) const = 0;

		virtual bool operator==(const Texture& other) const = 0;
	};

	class Texture2D : public Texture
	{
	public:
		static Ref<Texture2D> Create(uint32_t width, uint32_t heigth);
		static Ref<Texture2D> Create(const std::string& path);
	};
}