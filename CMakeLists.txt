cmake_minimum_required(VERSION 3.21)
project(LITW VERSION 2.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(LIB_SOURCES
    src/userinput.cpp
    src/Window.cpp
    src/widgets/ShellWidget.cpp
    src/widgets/Button.cpp
    src/widgets/Checkbox.cpp
    src/widgets/Toggle.cpp
    src/widgets/Separator.cpp
    src/widgets/Table.cpp
    src/widgets/EyesWidget.cpp
    src/widgets/text/Label.cpp
    src/widgets/text/Textbox.cpp
    src/widgets/text/LargeTextInput.cpp
    src/widgets/text/TextInput.cpp
    src/widgets/text/ScrollableTextBox.cpp
    src/widgets/containers/VerticalContainer.cpp
    src/widgets/containers/HorizontalContainer.cpp
)
add_library(LITW STATIC ${LIB_SOURCES})
add_library(LITW::LITW ALIAS LITW)
target_include_directories(LITW
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
if(WIN32)
    target_compile_options(LITW PRIVATE /utf-8)
    target_link_libraries(LITW PUBLIC user32 gdi32 shell32 advapi32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(LITW PUBLIC Threads::Threads)
endif()
option(LITW_BUILD_DEMO "Build the LITW demo executable" ${PROJECT_IS_TOP_LEVEL})
if(LITW_BUILD_DEMO)
    add_executable(LITWDemo Demo/MainDemo.cpp)
    target_link_libraries(LITWDemo PRIVATE LITW)
endif()
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
install(TARGETS LITW
    EXPORT LITWTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(EXPORT LITWTargets
    FILE LITWTargets.cmake
    NAMESPACE LITW::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LITW
)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/LITWConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    cmake/LITWConfig.cmake
    "${CMAKE_CURRENT_BINARY_DIR}/LITWConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/LITW
)

set(CPACK_PACKAGE_VENDOR "LITW")
include(CPack)
