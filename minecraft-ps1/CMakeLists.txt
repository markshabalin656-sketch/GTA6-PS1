cmake_minimum_required(VERSION 3.21)
project(MinecraftCreativePS1 LANGUAGES C CXX ASM)
psn00bsdk_add_executable(minecraft GPREL src/main.c)
psn00bsdk_add_cd_image(iso minecraft iso.xml DEPENDS minecraft system.cnf)
