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
        "src",
        "vendor/SDL3/include"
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
        libdirs { "vendor/SDL3/lib/windows" }
        links { "SDL3" }
        postbuildcommands {
            '{COPYFILE} "../vendor/SDL3/lib/windows/SDL3.dll" "%{cfg.targetdir}/SDL3.dll"'
        }

    filter "system:linux"
        defines { "PLATFORM_LINUX" }
        libdirs { "vendor/SDL3/lib/linux" }
        links { "SDL3" }
        runpathdirs { "%{cfg.targetdir}" }
        postbuildcommands {
            'cp -f ../vendor/SDL3/lib/linux/libSDL3.so* "%{cfg.targetdir}/" 2>/dev/null || true'
        }
