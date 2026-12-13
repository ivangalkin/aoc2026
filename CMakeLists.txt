cmake_minimum_required(VERSION 3.22)
project(aoc2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(ENABLE_HUGEPAGES "Enable huge-page linker alignment in Release builds" OFF)
option(ENABLE_PH "Enable pre-compiled headers" ON)

add_executable(aoc2026
#        01.cpp
#        02.cpp
#        03.cpp
#        04.cpp
#        05.cpp
#        06.cpp
#        07.cpp
#        08.cpp
#        09.cpp
#        10.cpp
#        11.cpp
         12.cpp
# infi
#        i2017.cpp
        )

# make sure to add .vscode/settings.json for GLIBC_TUNABLES environment variable
# for using transparent huge pages (madvise)
# {
# "cmake.environment": {
#   "GLIBC_TUNABLES": "glibc.malloc.hugetlb=1"
#  }
# }

target_compile_options(aoc2026 PRIVATE
  -D_GLIBCXX_ASSERTIONS -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=3 -DCMAKE_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
  $<$<CONFIG:Release>:-Werror -O3 -march=native -no-pie -fno-rtti>
  $<$<CONFIG:Debug>:-Werror -Og -no-pie>
)

target_link_options(aoc2026 PRIVATE
  $<$<CONFIG:Release>:-no-pie>
  $<$<AND:$<CONFIG:Release>,$<BOOL:${ENABLE_HUGEPAGES}>>:-Wl,-z,norelro -Wl,-z,max-page-size=0x200000 -Wl,-z,common-page-size=0x200000>
)

if(ENABLE_PH)
  target_precompile_headers(aoc2026 PRIVATE template.h)
endif()