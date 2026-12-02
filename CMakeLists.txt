cmake_minimum_required(VERSION 3.22)
project(aoc2026)

set(CMAKE_CXX_STANDARD 23)

add_executable(aoc2026
#        01.cpp
        02.cpp
#        03.cpp
#        04.cpp
#        05.cpp
#        06.cpp
#        07.cpp
#        08.cpp
#        09.cpp
#        10.cpp
#        11.cpp
#        12.cpp
        )

target_compile_options(aoc2026 PRIVATE
  $<$<CONFIG:Release>:-Werror -O3 -march=native>
  $<$<CONFIG:Debug>:-Werror -Og>
)
