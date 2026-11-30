#pragma once
#include "Event.h"

namespace HotFish
{
	class HOTFISH_API KeyEvent : public Event 
	{
	public:
		inline int GetKeyCode() const { return m_keycode; }

		EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)
	protected:
		KeyEvent(int keycode, int mods) : m_keycode(keycode), m_mods(mods) {}

		int m_keycode;
		int m_mods;
	};

	class HOTFISH_API KeyPressedEvent: public KeyEvent
	{
	public:
		KeyPressedEvent(int keycode, int repeatCount, int mods):
			KeyEvent(keycode, mods), m_repeatcount(repeatCount) {}

		inline int GetRepeaCount() const {return m_repeatcount;}
		inline int GetKeyMods() const { return m_mods; }

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyPressedEvent:  " << m_keycode << "( " << m_repeatcount << "repeats)";
            return ss.str();
		}

		EVENT_CLASS_TYPE(KeyPressed)

	private:
        int m_repeatcount;
	};

	class HOTFISH_API KeyReleasedEvent : public KeyEvent 
	{
	public:
		KeyReleasedEvent(int keycode, int mods) :
			KeyEvent(keycode, mods) {}

		inline int GetKeyMods() const { return m_mods; }

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyReleasedEvent:  " << m_keycode ;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyReleased) 
	};

	class HOTFISH_API KeyTypedEvent : public KeyEvent
	{
	public:
		KeyTypedEvent(int keycode) :
			KeyEvent(keycode, 0){}

		std::string ToString() const override
		{
			std::stringstream ss;
			ss << "KeyTypedEvent:  " << m_keycode ;
			return ss.str();
		}

		EVENT_CLASS_TYPE(KeyTyped)

	};
}