cmake_minimum_required(VERSION 3.20)
project(JustCheat)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)


# Change with your own config
set(CMAKE_C_COMPILER "C:/Qt/Tools/mingw1310_64/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/Qt/Tools/mingw1310_64/bin/g++.exe")
set(Qt6_DIR "C:/Qt/6.11.1/mingw_64/lib/cmake/Qt6")
set(CMAKE_PREFIX_PATH "C:/Qt/6.11.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)

add_executable(JustCheat WIN32
    main.cpp
    src/Utils.cpp
)

target_include_directories(JustCheat PRIVATE src)

target_link_libraries(JustCheat PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
)


add_custom_command(TARGET JustCheat POST_BUILD
    COMMAND "C:/Qt/6.11.1/mingw_64/bin/windeployqt.exe" $<TARGET_FILE:JustCheat>
)
