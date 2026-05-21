cmake_minimum_required(VERSION 4.2)
project(Set9)

set(CMAKE_CXX_STANDARD 20)

add_executable(p1 p1_hafman.cpp)
add_executable(p2 p2_toLZW.cpp)
add_executable(p3 p3_fromLZW.cpp)
add_executable(a1 a1/stringSorter.cpp)
add_executable(a1m a1/codeforces/a1m_merge.cpp)
add_executable(a1q a1/codeforces/a1q_quick.cpp)
add_executable(a1r a1/codeforces/a1r_radix.cpp)
add_executable(a1rq a1/codeforces/a1rq_radick.cpp)
