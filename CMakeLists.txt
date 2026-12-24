cmake_minimum_required(VERSION 3.10)
project(version_help_widget VERSION 2.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(GNUInstallDirs)

# 复用父工程已经找到的 Qt；否则 Qt6 优先、找不到再回退 Qt5。
if(TARGET Qt6::Widgets)
  set(QT_VERSION_MAJOR 6)
elseif(TARGET Qt5::Widgets)
  set(QT_VERSION_MAJOR 5)
else()
  find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
endif()
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# -----------------------------------------------------------------------------
# 头文件依赖：version_help::widget
#   - 整个组件只有一个 version_help_widget.h，不需要编译库、moc 或 qrc。
#   - 版本号和改动历史由调用方以参数传入，组件不读取任何文件。
# -----------------------------------------------------------------------------
add_library(version_help_widget INTERFACE)
add_library(version_help::widget ALIAS version_help_widget)

target_include_directories(version_help_widget INTERFACE
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/version_help_widget>"
)
target_compile_features(version_help_widget INTERFACE cxx_std_17)
target_link_libraries(version_help_widget INTERFACE Qt${QT_VERSION_MAJOR}::Widgets)

# 源码统一为 UTF-8（无 BOM）。MSVC 默认按系统代码页读取源文件，
# 需要 /utf-8 才能正确处理中文字符串；该选项会随目标自动传给使用方。
if(MSVC)
  target_compile_options(version_help_widget INTERFACE
    "$<$<COMPILE_LANGUAGE:CXX>:/utf-8>"
  )
endif()

# 安装导出后的目标名同样为 version_help::widget。
set_target_properties(version_help_widget PROPERTIES EXPORT_NAME widget)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(_version_help_top_level ON)
  set(_version_help_demo_default ON)
  set(_version_help_tests_default ON)
else()
  set(_version_help_top_level OFF)
  set(_version_help_demo_default OFF)
  set(_version_help_tests_default OFF)
endif()

# -----------------------------------------------------------------------------
# Demo 可执行文件
#   - 作为顶层项目时默认构建；
#   - 作为 add_subdirectory / FetchContent 依赖时默认不构建，避免污染使用方。
# -----------------------------------------------------------------------------
option(VERSION_HELP_BUILD_DEMO "构建 Version Help Widget 示例程序" ${_version_help_demo_default})

if(VERSION_HELP_BUILD_DEMO)
  add_executable(version_help_demo main.cpp)
  target_link_libraries(version_help_demo PRIVATE version_help::widget)
endif()

# -----------------------------------------------------------------------------
# 单元测试（需要 Qt Test 模块；仅顶层构建默认开启）
# -----------------------------------------------------------------------------
option(VERSION_HELP_BUILD_TESTS "构建单元测试" ${_version_help_tests_default})

if(VERSION_HELP_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

# -----------------------------------------------------------------------------
# 安装 / 导出（仅顶层构建）：
#   find_package(version_help_widget CONFIG REQUIRED)
#   target_link_libraries(my_app PRIVATE version_help::widget)
# -----------------------------------------------------------------------------
if(_version_help_top_level)
  include(CMakePackageConfigHelpers)

  install(TARGETS version_help_widget
    EXPORT version_help_widgetTargets
  )
  install(FILES
    version_help_widget.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/version_help_widget
  )
  install(EXPORT version_help_widgetTargets
    FILE version_help_widgetTargets.cmake
    NAMESPACE version_help::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/version_help_widget
  )

  configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/version_help_widgetConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/version_help_widgetConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/version_help_widget"
  )
  write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/version_help_widgetConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
  )
  install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/version_help_widgetConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/version_help_widgetConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/version_help_widget
  )
endif()
