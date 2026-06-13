cmake_minimum_required(VERSION 4.3.2)

set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
function(_qt_add_executable target)
    qt_add_executable(${target})
endfunction()

project(freetext VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

_qt_add_executable(freetext)

target_compile_features(freetext PRIVATE cxx_std_23)

target_sources(freetext
    PRIVATE FILE_SET cxx_modules TYPE CXX_MODULES FILES
        # math.cppm           # 模块文件
    PRIVATE
        main.cpp
        window.cpp
        window.h
        window.ui
        textedit.h textedit.cpp
        appcontroller.h appcontroller.cpp
        documentstorage.h documentstorage.cpp
)

target_include_directories(freetext PRIVATE .)

target_link_libraries(freetext 
    PRIVATE 
        Qt6::Widgets
)

set_target_properties(freetext PROPERTIES
    AUTORCC TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
set(CMAKE_INSTALL_PREFIX "/opt/freetext" CACHE PATH "Install path prefix" FORCE)
install(TARGETS freetext
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_app_script(
    TARGET freetext
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
