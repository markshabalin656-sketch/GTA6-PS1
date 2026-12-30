cmake_minimum_required(VERSION 3.21)

project(MonopolyPS1 LANGUAGES C CXX ASM VERSION 0.1.0)

psn00bsdk_add_executable(monopoly GPREL
    src/main.c
    src/game.c
)

psn00bsdk_add_cd_image(
    iso
    monopoly
    iso.xml
    DEPENDS monopoly system.cnf
)
