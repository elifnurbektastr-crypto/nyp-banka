cmake_minimum_required(VERSION 3.10)
project(NypBanka CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB KAYNAKLAR ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(banka ${KAYNAKLAR})
target_include_directories(banka PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(MSVC)
    # Kaynak dosyalar UTF-8; Türkçe metinler bozulmasın.
    target_compile_options(banka PRIVATE /utf-8 /W4)
else()
    target_compile_options(banka PRIVATE -Wall -Wextra -pedantic)
endif()
