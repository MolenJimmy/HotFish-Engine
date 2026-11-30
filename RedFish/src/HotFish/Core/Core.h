#pragma once
#pragma warning(disable : 4251)
#include <memory>
#ifdef HF_PLATFORM_WINDOWS
	#define HOTFISH_API
#else
	#error HotFish only supports Windows!
#endif

#ifdef HF_ENABLE_ASSERT
	#define HF_ASSERT(x, ...) {if(!(x)) {HZ_ERROR("Assertion Failed:{0}",__VA__ARGS__); __debugbreak();}}
	#define HF_CORE_ASSERT(x, ...) {if(!(x)) {HZ_CORE_ERROR("Assertion Failed:{0}",__VA__ARGS__); __debugbreak();}}
#endif
	#define HF_ASSERT(x, ...)
	#define HF_CORE_ASSERT(x, ...)

#define BIT(x) (1 << x)

#define HF_BIND_EVENT_FN(fn) std::bind(&fn, this, std::placeholders::_1)


namespace HotFish
{
	template<typename T>
	using Scope = std::unique_ptr<T>;

	template<typename T>
	using Ref = std::shared_ptr<T>;

	template<typename T, typename ... Args>
	constexpr Ref<T> CreateRef(Args&& ... args)
	{
		return std::make_shared<T>(std::forward<Args>(args)...);
	}
}
