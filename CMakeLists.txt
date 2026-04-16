cmake_minimum_required(VERSION 3.16)

project(recluse VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")
set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
add_definitions(-DQT_NO_DEBUG_OUTPUT)

find_package(Qt6 REQUIRED COMPONENTS Quick Core)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(apprecluse
    main.cpp
)

qt_add_qml_module(apprecluse
    URI recluse
    QML_FILES Main.qml
    RESOURCES icons/folder.svg
    SOURCES backend.h backend.cpp
)

set_target_properties(apprecluse PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(apprecluse
    PRIVATE Qt6::Quick Qt6::Core
)

if(NOT ANDROID)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    target_link_libraries(apprecluse PRIVATE Qt6::Widgets)
endif()

if(ANDROID)
    set(CMAKE_ANDROID_API 34)
    find_package(Qt6 REQUIRED COMPONENTS QuickControls2 )
    target_link_libraries(apprecluse PRIVATE Qt6::QuickControls2)

    set_property(TARGET apprecluse PROPERTY QT_ANDROID_TARGET_SDK_VERSION 34)
    set_property(TARGET apprecluse PROPERTY QT_ANDROID_MIN_SDK_VERSION 24)
    set_target_properties (apprecluse PROPERTIES OUTPUT_NAME "Recluse")

    qt_add_android_permission(apprecluse
        NAME "android.permission.READ_EXTERNAL_STORAGE"
        MAX_SDK_VERSION 32
    )
    qt_add_android_permission(apprecluse
        NAME "android.permission.WRITE_EXTERNAL_STORAGE"
        MAX_SDK_VERSION 32
    )
    qt_add_android_permission(apprecluse
        NAME "android.permission.MANAGE_EXTERNAL_STORAGE"
    )

    set_property(TARGET apprecluse PROPERTY
        QT_ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android"
    )
    set_target_properties(apprecluse PROPERTIES
        QT_ANDROID_APP_ICON "@mipmap/ic_launcher"
    )

endif()

install(TARGETS apprecluse
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)