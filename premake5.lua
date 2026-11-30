workspace "RedFish"
	architecture "x64"

	configurations { "Debug", "Release","Dist" }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

project "RedFish"
	location "RedFish"
	kind "StaticLib"
	language "C++"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin_int/" .. outputdir .. "/%{prj.name}")

	pchheader "hfpch.h"
	pchsource "RedFish/src/hfpch.cpp"

	files
	{
		"%{prj.name}/**.h",
        "%{prj.name}/**.cpp",
        "%{prj.name}/vendor/stb_image/**.h"
	}
	removefiles
	{
		"RedFish/vendor/spdlog/**",
		"RedFish/vendor/GLFW/**",
		"RedFish/vendor/GLAD/**",
		"RedFish/vendor/imgui/**",
		"RedFish/vendor/glm/**"
	}

	includedirs
	{
		"%{prj.name}/vendor/spdlog/include",
		"%{prj.name}/src",
		"%{prj.name}/vendor/GLFW/include",
		"%{prj.name}/vendor/GLFW/deps",
		"%{prj.name}/vendor/GLAD/include",
		"%{prj.name}/vendor/imgui",
		"%{prj.name}/vendor/imgui/backends",
		"%{prj.name}/vendor/glm",
		"%{prj.name}/vendor/stb_image"
	}

	links
	{
		"GLFW",
		"GLAD",
		"imgui",
		"glm"
	}

	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"
		buildoptions "/utf-8"
        defines
		{
            "HF_PLATFORM_WINDOWS"
		}

	filter "configurations:Debug"
		defines "HF_DEBUG"
		symbols "On"

    filter "configurations:Release"
    	defines "HF_RELEASE"
    	optimize "On"

    filter "configurations:Dist"
    	defines "HF_DIST"
		optimize "On"

project "SandBox"
	location "SandBox"
	kind "ConsoleApp"
	language "C++"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin_int/" .. outputdir .. "/%{prj.name}")

	files
	{
		"%{prj.name}/**.h",
        "%{prj.name}/**.cpp"
	}

	includedirs
	{
		"RedFish/vendor/spdlog/include",
		"RedFish/src",
		"RedFish/vendor/imgui",
		"RedFish/vendor/glm"
	}

	links
	{
        "RedFish"
	}

	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"
		buildoptions "/utf-8"
        defines
		{
            "HF_PLATFORM_WINDOWS",
		}

	filter "configurations:Debug"
		defines "HF_DEBUG"
		symbols "On"

    filter "configurations:Release"
    	defines "HF_RELEASE"
    	optimize "On"

    filter "configurations:Dist"
    	defines "HF_DIST"
		optimize "On"


project "HotFish-Editor"
	location "HotFish-Editor"
	kind "ConsoleApp"
	language "C++"

	targetdir ("bin/" .. outputdir .. "/%{prj.name}")
	objdir ("bin_int/" .. outputdir .. "/%{prj.name}")

	files
	{
		"%{prj.name}/**.h",
        "%{prj.name}/**.cpp"
	}

	includedirs
	{
		"RedFish/vendor/spdlog/include",
		"RedFish/src",
		"RedFish/vendor/imgui",
		"RedFish/vendor/glm"
	}

	links
	{
        "RedFish"
	}

	filter "system:windows"
		cppdialect "C++17"
		staticruntime "On"
		systemversion "latest"
		buildoptions "/utf-8"
        defines
		{
            "HF_PLATFORM_WINDOWS",
		}

	filter "configurations:Debug"
		defines "HF_DEBUG"
		symbols "On"

    filter "configurations:Release"
    	defines "HF_RELEASE"
    	optimize "On"

    filter "configurations:Dist"
    	defines "HF_DIST"
		optimize "On"


group "Dependencies"
	include "RedFish/vendor/GLFW"
	include "RedFish/vendor/GLAD"
	include "RedFish/vendor/imgui"
	include "RedFish/vendor/glm"
group ""