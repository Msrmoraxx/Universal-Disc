cmake_minimum_required(VERSION 3.21)
project(UniversalDisc VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Gui Widgets)
qt_standard_project_setup()

add_executable(UniversalDisc
    src/main.cpp
    src/MainWindow.h
    src/MainWindow.cpp
    src/DiscScanner.h
    src/DiscScanner.cpp
    src/GameLibrary.h
    src/GameLibrary.cpp
    src/platforms/IPlatformModule.h
    src/platforms/PCModule.h
    src/platforms/PCModule.cpp
    src/platforms/PS4Module.h
    src/platforms/PS4Module.cpp
    src/platforms/XboxOneModule.h
    src/platforms/XboxOneModule.cpp
)

target_link_libraries(UniversalDisc PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

if(WIN32)
    target_compile_definitions(UniversalDisc PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

include(GNUInstallDirs)
install(TARGETS UniversalDisc RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
