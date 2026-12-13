add_rules("mode.releasedbg", "mode.release", "mode.debug")
add_rules("plugin.compile_commands.autoupdate", { outputdir = "build", })
set_defaultmode "releasedbg"

includes "day1"
