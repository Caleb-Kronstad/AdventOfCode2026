newoption {
    trigger = "day",
    value = "DIR",
    description = "Directory containing the C++ sources to build"
}

local day = _OPTIONS["day"] or "Day1"

workspace "AdventOfCode"
    location ("build/" .. day)
    configurations { "Debug", "Release" }

project (day)
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    targetdir ("bin/%{cfg.buildcfg}/" .. day)
    objdir ("build/" .. day .. "/obj/%{cfg.buildcfg}")
    files { day .. "/**.cpp", day .. "/**.h", day .. "/**.hpp" }

    filter "configurations:Debug"
        symbols "On"

    filter "configurations:Release"
        optimize "On"
