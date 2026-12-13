add_rules("mode.releasedbg", "mode.release", "mode.debug")
add_rules("plugin.compile_commands.autoupdate", { outputdir = "build", })
set_defaultmode "releasedbg"

add_cxxflags "-fmodules"
set_policy("build.c++.modules", true)
set_languages "c++26"
add_cxxflags "-fno-exceptions"
add_defines [[INPUT_DATA_PATH="$(projectdir)/data"]]

includes "common"
includes "day1"
includes "day2"
