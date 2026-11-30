#pragma once
#include "HotFish/Core/Input.h"

namespace HotFish
{
	class WindowsInput: public Input
	{
	protected:
		virtual bool isKeyPressedImpl(int keycode) override;
		virtual bool isMouseButtonPressedImpl(int button) override;
		virtual std::pair<float, float> GetMousePositionImpl() override;
	};
}