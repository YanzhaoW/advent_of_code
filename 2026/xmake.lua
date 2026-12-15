add_rules("mode.releasedbg", "mode.release", "mode.debug")
add_rules("plugin.compile_commands.autoupdate", { outputdir = "build", })
set_defaultmode "releasedbg"

add_cxxflags "-fmodules"
set_policy("build.c++.modules", true)
set_languages "c++26"
add_cxxflags "-fno-exceptions"
add_defines [[INPUT_DATA_PATH="$(projectdir)/data"]]
add_cxxflags "-fabi-version=20"

add_requires("cxxopts 3.3.1", "magic_enum 0.10.0")



includes "common"
includes "day1"
includes "day2"
includes "day3"
includes "day4"

target "main"
do
    set_kind "binary"
    add_files "main.cpp"
    set_basename "main"
    add_deps("day1", "day2", "day3", "day4", "common")
    add_packages("cxxopts", "magic_enum")
    add_defines "CXXOPTS_NO_EXCEPTIONS"
end
