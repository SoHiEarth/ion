cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
string(TIMESTAMP BUILD_TIMESTAMP "%Y%m%d-%H%M%S")

project(ion LANGUAGES C CXX VERSION 1.0 DESCRIPTION "ion")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
find_package(box2d CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(FFMPEG REQUIRED COMPONENTS
    avcodec
    avformat
    avutil
    swscale
)
find_package(glad CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Stb REQUIRED)
find_package(tinyfiledialogs CONFIG REQUIRED)
find_package(Python3 COMPONENTS Development REQUIRED)
find_package(pugixml CONFIG REQUIRED)

add_library(ion-base STATIC)
add_library(ion::base ALIAS ion-base)

set_target_properties(ion-base PROPERTIES
    EXPORT_NAME base
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)
target_compile_features(ion-base PUBLIC cxx_std_20)
target_compile_definitions(ion-base PUBLIC
  ION_BUILD_VERSION="${PROJECT_VERSION}"
  ION_BUILD_TIMESTAMP="${BUILD_TIMESTAMP}"
)
target_sources(ion-base PRIVATE
  src/base/assets.cc
  src/base/base_pipeline.cc
  src/base/defaults.cc
  src/base/log.cc
  src/base/gpu_data.cc
  src/base/shader.cc
  src/base/script.cc
  src/base/systems.cc
  src/base/render.cc
  src/base/texture.cc
  src/base/physics.cc
  src/base/video.cc
  src/base/world.cc
)

target_include_directories(ion-base PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${FFMPEG_INCLUDE_DIRS}>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_link_directories(ion-base PUBLIC $<BUILD_INTERFACE:${FFMPEG_LIBRARY_DIRS}>)
target_link_libraries(ion-base PUBLIC
    box2d::box2d
    fmt::fmt
    ${FFMPEG_LIBRARIES}
    glad::glad
    glfw
    glm::glm
    OpenGL::GL
    tinyfiledialogs::tinyfiledialogs
    Python3::Python
    pugixml::pugixml
)

install(TARGETS ion-base EXPORT ion-base-targets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT ion-base-targets
  FILE ion-base-targets.cmake
  NAMESPACE ion::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ion-base
)

configure_package_config_file(
  ${CMAKE_CURRENT_LIST_DIR}/cmake/ion-base-config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/ion-base-config.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ion-base
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/ion-base-config-version.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY AnyNewerVersion
)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/ion-base-config.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/ion-base-config-version.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/ion-base
)


find_package(ImGui CONFIG REQUIRED)
add_executable(ion-dev)
target_compile_features(ion-dev PRIVATE cxx_std_20)
target_sources(ion-dev PRIVATE
  src/dev/gui.cc
  src/dev/inspector.cc
  src/dev/main.cc
  src/dev/startwindow.cc
)
target_compile_definitions(ion-dev PRIVATE
  ION_BUILD_VERSION="${PROJECT_VERSION}"
  ION_DEVELOPMENT
  ION_IMPORTS
)
set_target_properties(ion-dev PROPERTIES VERSION ${PROJECT_VERSION})
target_include_directories(ion-dev PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_directories(ion-dev PRIVATE $<BUILD_INTERFACE:${FFMPEG_LIBRARY_DIRS}>)
target_link_libraries(ion-dev PRIVATE
    imgui::imgui
    ion-base
)
