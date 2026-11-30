#pragma once

#include "HotFish/Core/Core.h"
#include "spdlog/spdlog.h"
#include <spdlog/sinks/stdout_color_sinks.h>
#include "spdlog/fmt/ostr.h"

namespace HotFish {

	class HOTFISH_API Log
	{
	public:
		static void Init();

		inline static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
		inline static std::shared_ptr<spdlog::logger>& GetClientLogger() {return s_ClientLogger; }

    private:
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;
	};

}

//Core log macros
#define HF_CORE_FATAL(...) ::HotFish::Log::GetCoreLogger()->fatal(__VA_ARGS__)
#define HF_CORE_ERROR(...) ::HotFish::Log::GetCoreLogger()->error(__VA_ARGS__)
#define HF_CORE_WARN(...)  ::HotFish::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define HF_CORE_INFO(...)  ::HotFish::Log::GetCoreLogger()->info(__VA_ARGS__)
#define HF_CORE_TRACE(...) ::HotFish::Log::GetCoreLogger()->trace(__VA_ARGS__)

//Client log macros
#define HF_CLIENT_FATAL(...) ::HotFish::Log::GetClientLogger()->fatal(__VA_ARGS__)
#define HF_CLIENT_ERROR(...) ::HotFish::Log::GetClientLogger()->error(__VA_ARGS__)
#define HF_CLIENT_WARN(...)  ::HotFish::Log::GetClientLogger()->warn(__VA_ARGS__)
#define HF_CLIENT_INFO(...)  ::HotFish::Log::GetClientLogger()->info(__VA_ARGS__)
#define HF_CLIENT_TRACE(...) ::HotFish::Log::GetClientLogger()->trace(__VA_ARGS__)

//Client log macros (short aliases)
#define HF_FATAL(...)  ::HotFish::Log::GetClientLogger()->fatal(__VA_ARGS__)
#define HF_ERROR(...)  ::HotFish::Log::GetClientLogger()->error(__VA_ARGS__)
#define HF_WARN(...)   ::HotFish::Log::GetClientLogger()->warn(__VA_ARGS__)
#define HF_INFO(...)   ::HotFish::Log::GetClientLogger()->info(__VA_ARGS__)
#define HF_TRACE(...)  ::HotFish::Log::GetClientLogger()->trace(__VA_ARGS__)

