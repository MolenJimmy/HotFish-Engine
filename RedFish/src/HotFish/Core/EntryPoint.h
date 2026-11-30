#pragma once

#ifdef HF_PLATFORM_WINDOWS

extern HotFish::Application* HotFish::CreateApplication();

int main(int argc, char** argv) 
{
	HotFish::Log::Init();

	HF_PROFILE_BEGIN_SESSION("Startup", "Profile-Startup.json");
	auto app = HotFish::CreateApplication();
	HF_PROFILE_END_SESSION();

	HF_PROFILE_BEGIN_SESSION("Runtime", "Profile-Runtime.json");
	app->Run();
	HF_PROFILE_END_SESSION();

	HF_PROFILE_BEGIN_SESSION("Shutdown", "Profile-Shutdown.json");
	delete app;
	HF_PROFILE_END_SESSION();
}

#endif
