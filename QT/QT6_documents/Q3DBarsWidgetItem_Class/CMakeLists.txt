cmake_minimum_required(VERSION 3.19)
project(Q3DBarsWidgetItem_Class LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Widgets
    QuickWidgets  ##include <QtGraphs> 사용위해 입력
    Graphs  ##include <QtGraphs> 사용위해 입력
    GraphsWidgets  ##include <QtGraphs> 사용위해 입력
)

qt_standard_project_setup()

qt_add_executable(Q3DBarsWidgetItem_Class
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    widget.ui
)

target_link_libraries(Q3DBarsWidgetItem_Class
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::QuickWidgets  ##include <QtGraphs> 사용위해 입력
        Qt::Graphs  ##include <QtGraphs> 사용위해 입력
        Qt::GraphsWidgets  ##include <QtGraphs> 사용위해 입력
)

install(TARGETS Q3DBarsWidgetItem_Class
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Q3DBarsWidgetItem_Class
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
