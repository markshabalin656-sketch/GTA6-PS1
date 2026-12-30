cmake_minimum_required(VERSION 3.21)
project(CrashTestPS1 C ASM)
psn00bsdk_add_executable(crashtest GPREL src/main.c)
psn00bsdk_add_cd_image(iso crashtest iso.xml DEPENDS crashtest system.cnf)
