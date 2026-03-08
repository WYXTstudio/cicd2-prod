cmake_minimum_required(VERSION 3.24)

project(textstats
    VERSION 1.2.0
    DESCRIPTION "Production-style C++ project with CMake, tests, packaging, and GitHub Actions"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(TEXTSTATS_ENABLE_WARNINGS "Enable compiler warnings" ON)
option(TEXTSTATS_ENABLE_SANITIZERS "Enable sanitizers for Debug builds" OFF)
option(TEXTSTATS_ENABLE_CLANG_TIDY "Enable clang-tidy if available" OFF)
option(TEXTSTATS_BUILD_TESTS "Build tests" ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Sanitizers)
include(GNUInstallDirs)
include(CTest)

include(FetchContent)
FetchContent_Declare(
    fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG 10.2.1
)
FetchContent_MakeAvailable(fmt)

add_library(textstats_lib
    src/stats.cpp
    src/formatter.cpp
)
add_library(textstats::lib ALIAS textstats_lib)

target_include_directories(textstats_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(textstats_lib
    PUBLIC fmt::fmt
)

target_compile_features(textstats_lib PUBLIC cxx_std_17)
textstats_set_project_warnings(textstats_lib)
textstats_enable_sanitizers(textstats_lib)

if(TEXTSTATS_ENABLE_CLANG_TIDY)
    find_program(CLANG_TIDY_EXE NAMES clang-tidy)
    if(CLANG_TIDY_EXE)
        set_target_properties(textstats_lib PROPERTIES CXX_CLANG_TIDY "${CLANG_TIDY_EXE};--warnings-as-errors=*")
    endif()
endif()

add_executable(textstats src/main.cpp)
add_executable(textstats::cli ALIAS textstats)
target_link_libraries(textstats PRIVATE textstats_lib)
textstats_set_project_warnings(textstats)
textstats_enable_sanitizers(textstats)

if(BUILD_TESTING AND TEXTSTATS_BUILD_TESTS)
    add_executable(textstats_tests tests/test_stats.cpp)
    target_link_libraries(textstats_tests PRIVATE textstats_lib)
    textstats_set_project_warnings(textstats_tests)
    textstats_enable_sanitizers(textstats_tests)
    add_test(NAME textstats_tests COMMAND textstats_tests)
endif()

install(TARGETS textstats textstats_lib
    EXPORT textstatsTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT textstatsTargets
    FILE textstatsTargets.cmake
    NAMESPACE textstats::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/textstats
)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/textstatsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/textstatsConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/textstats
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/textstatsConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/textstatsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/textstatsConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/textstats
)

set(CPACK_PACKAGE_NAME "textstats")
set(CPACK_PACKAGE_VENDOR "demo")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Production-style sample C++ app")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_CONTACT "demo@example.com")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_GENERATOR "TGZ;ZIP")
include(CPack)
