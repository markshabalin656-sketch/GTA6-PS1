cmake_minimum_required(VERSION 3.21)

project(
    GTA6_PS1
    LANGUAGES C CXX ASM
    VERSION 0.1.0
    DESCRIPTION "Retro open-world PS1 prototype"
)

psn00bsdk_add_executable(gta6 GPREL src/main.c src/world.c src/characters.c)

psn00bsdk_add_cd_image(
    iso
    gta6
    iso.xml
    DEPENDS gta6 system.cnf
)
