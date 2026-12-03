#!/bin/bash
set -e

cmake -B build -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DENABLE_HUGEPAGES=ON
cmake --build build

sudo chmod 1777 /dev/hugepages
sudo sysctl -w vm.compact_memory=1
sudo sysctl -w vm.nr_hugepages=16
grep HugePages_ /proc/meminfo

hugeedit --text --data build/aoc2026

LD_PRELOAD=/usr/lib/x86_64-linux-gnu/libhugetlbfs.so.0 \
GLIBC_TUNABLES=glibc.malloc.hugetlb=2 \
HUGETLB_VERBOSE=3 \
./build/aoc2026
