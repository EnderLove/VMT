workspace "Workspace"
    architecture "x86_64"
    startproject "VMT"

    location "build"

    configurations {
        "Debug",
        "Release"
    }

project "VMT"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++17"

    targetdir ("build/bin/%{cfg.buildcfg}")
    objdir ("build/bin-int/%{cfg.buildcfg}")

    files {
        "src/**.cpp",
        "include/**.h",
        "include/**.hpp"
    }

    includedirs {
        "include",
        "src"
    }

    filter "configurations:Debug"
        defines { "DEBUG" }
        symbols "On"
    filter "configurations:Release"
        defines { "NDEBUG" }
        optimize "On"

    filter "system:windows"
        systemversion "latest"
        defines { "PLATFORM_WINDOWS", "_CRT_SECURE_NO_WARNINGS" }

    filter "system:linux"
        defines { "PLATFORM_LINUX" }

