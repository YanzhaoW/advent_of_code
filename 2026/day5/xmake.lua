target "day5"
do
    set_kind "moduleonly"
    add_files "*.cppm"
    add_deps "common"
    add_packages "magic_enum"
end
