includes "src"

target "day1"
do
    set_kind "binary"
    add_files "main.cpp"
    set_basename "day1"
    add_deps "day1_lib"
    add_defines [[INPUT_PATH="$(projectdir)/data/day1_input.txt"]]
end
