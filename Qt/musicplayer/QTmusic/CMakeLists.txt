cmake_minimum_required(VERSION 4.3.2)

set(CMAKE_CXX_MODULE_STD "experimental")

project(QTmusic VERSION 0.1 LANGUAGES CXX)

set(QT_QML_GENERATE_QMLLS_INI ON)

# 查找 Qt6 组件
find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia)
qt_standard_project_setup(REQUIRES 6.11)

# C++ 后端源文件（路径与你的 tree 输出一致）
set(SOURCES_CXX
    src/musicmanager.cpp
    src/playlistmodel.cpp
    src/metadatareader.cpp
)

# QML 模块定义
qt_add_qml_module(appQTmusic
    URI QTmusic
    VERSION 1.0
    SOURCES
        main.cpp
        ${SOURCES_CXX}
        ${HEADERS_H}
    QML_FILES
        qml/Main.qml
        qml/components/ControlBar.qml
        qml/components/PlaylistView.qml
        qml/components/VolumeSlider.qml
        qml/components/ProgressBar.qml
        qml/styles/Style.qml
    RESOURCES
        resources/qml.qrc

)

# 设置 QML 输出目录，避免 CMake 警告
set_target_properties(appQTmusic PROPERTIES
    QT_QML_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/qml"
)

# 注册头文件，让 AUTOMOC 正确发现并配对

target_sources(appQTmusic PRIVATE
    src/musicmanager.h
    src/playlistmodel.h
    src/metadatareader.h
)

# 包含头文件路径（虽然现在 .cpp 内定义类，但留作将来使用）
target_include_directories(appQTmusic PRIVATE src)

# C++ 标准
target_compile_features(appQTmusic PRIVATE cxx_std_23)

# 链接库
target_link_libraries(appQTmusic
    PRIVATE
        Qt6::Quick
        Qt6::Multimedia
)

# 安装相关（可选，如果不需要可以注释）
include(GNUInstallDirs)
set(CMAKE_INSTALL_PREFIX "/opt/${PROJECT_NAME}" CACHE PATH "Install path prefix" FORCE)
install(TARGETS appQTmusic
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
