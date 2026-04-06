cmake_minimum_required(VERSION 4.3)
project(bpm_calculator)

FILE(GLOB MySources *.c ID3v2_tag/*.c)
FILE(GLOB MyHeaders *.h ID3v2_tag/*.h)

add_executable(${PROJECT_NAME} ${MySources} ${MyHeaders})

