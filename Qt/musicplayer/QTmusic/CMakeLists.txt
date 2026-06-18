cmake_minimum_required(VERSION 4.3.2)

project(QTmusic VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia)
qt_standard_project_setup(REQUIRES 6.11)

set(SOURCES_CXX
    src/musicmanager.cpp
    src/playlistmodel.cpp
    src/metadatareader.cpp
)

qt_add_executable(appQTmusic
    main.cpp
    ${SOURCES_CXX}
)

qt_add_qml_module(appQTmusic
    URI QTmusic
    VERSION 1.0
    QML_FILES
        qml/Window.qml
        qml/Content.qml
        qml/Actions.qml
        qml/Dialogs.qml
        qml/Player.qml
)

set_target_properties(appQTmusic PROPERTIES
    QT_QML_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/qml"
)

target_sources(appQTmusic PRIVATE
    src/musicmanager.h
    src/playlistmodel.h
    src/metadatareader.h
)

target_include_directories(appQTmusic PRIVATE src)

target_compile_features(appQTmusic PRIVATE cxx_std_23)

target_link_libraries(appQTmusic
    PRIVATE
        Qt6::Quick
        Qt6::Multimedia
)

include(GNUInstallDirs)
set(CMAKE_INSTALL_PREFIX "/opt/${PROJECT_NAME}" CACHE PATH "Install path prefix" FORCE)
install(TARGETS appQTmusic
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
