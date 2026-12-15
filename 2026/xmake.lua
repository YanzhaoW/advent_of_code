add_rules("mode.releasedbg", "mode.release", "mode.debug")
add_rules("plugin.compile_commands.autoupdate", { outputdir = "build", })
set_defaultmode "releasedbg"

add_cxxflags("-fmodules", "-freflection", { force = true, })
set_policy("build.c++.modules", true)
set_languages "c++26"
add_cxxflags "-fno-exceptions"
add_defines [[INPUT_DATA_PATH="$(projectdir)/data"]]
add_cxxflags "-fabi-version=20"

add_requires("cxxopts 3.3.1", "magic_enum 0.10.0")

includes "common"
includes "day*"

local days = os.dirs "day*"
table.sort(days)
local all_deps = table.join(days, { "common", })

local days_str = table.concat(days, " ")

target "main"
do
    set_kind "binary"
    add_files "main.cpp"
    add_files "*.cppm"
    set_basename "main"
    add_deps(table.unpack(all_deps))
    add_packages("cxxopts", "magic_enum")
    add_defines("CXXOPTS_NO_EXCEPTIONS", string.format('DAYS_STR="%s"', days_str))
end
