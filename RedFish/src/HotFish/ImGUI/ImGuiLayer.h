#pragma once

#include "HotFish/Core/Layer.h"
#include "HotFish/Event/ApplicationEvent.h"
#include "HotFish/Event/KeyEvent.h"
#include "HotFish/Event/MouseEvent.h"
#include "HotFish/Event/Event.h"

namespace HotFish
{
	class HOTFISH_API ImGuiLayer : public Layer
	{
	public:
		ImGuiLayer();
		~ImGuiLayer();

		virtual void OnAttach() override;
		virtual void OnDetach() override;
		virtual void OnImGuiRender() override;
		void Begin();
		void End();
	private:

		float m_Time = 0.0f;

	};
}
