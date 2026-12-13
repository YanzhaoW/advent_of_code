add_cxxflags "-fmodules"
set_policy("build.c++.modules", true)

target "day1"
do
    set_kind "binary"
    add_files "main.cpp"
    set_basename "day1"
    set_languages "c++26"
    add_cxxflags("-fno-exceptions", { public = true, })
end
