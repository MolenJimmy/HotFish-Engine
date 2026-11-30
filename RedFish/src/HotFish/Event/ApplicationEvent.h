#pragma once
#include"Event.h"

namespace HotFish
{
	class HOTFISH_API WindowResizeEvent : public Event 
	{
    public:
		WindowResizeEvent(unsigned int width, unsigned int height)
			: m_width(width), m_height(height) {}

		inline unsigned int GetWidth() const {return m_width;}
        inline unsigned int GetHeight() const {return m_height;}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "WindowResizeEvent:" << m_width << "," << m_height;
            return ss.str();
		}

		EVENT_CLASS_TYPE(WindowResize)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	private:
		unsigned int m_width, m_height;
	};


	class HOTFISH_API WindowCloseEvent : public Event
	{
	public:
		WindowCloseEvent(){}
		EVENT_CLASS_TYPE(WindowClose)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	private:
	};

	class HOTFISH_API AppTickEvent : public Event
	{
	public:
		AppTickEvent() {}
		EVENT_CLASS_TYPE(AppTick)
		EVENT_CLASS_CATEGORY(EventCategoryApplication)
	private:
	};

	class HOTFISH_API AppUpdateEvent : public Event
	{
	public:
		AppUpdateEvent() {}
		EVENT_CLASS_TYPE(AppUpdate)
			EVENT_CLASS_CATEGORY(EventCategoryApplication)
	private:
	};

	class HOTFISH_API AppenRenderEvent : public Event
	{
	public:
		AppenRenderEvent() {}
		EVENT_CLASS_TYPE(AppenRender)
			EVENT_CLASS_CATEGORY(EventCategoryApplication)
	private:
	};



}