find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Test)

add_executable(version_help_widget_tests
  tst_version_help_widget.cpp
)

set_target_properties(version_help_widget_tests PROPERTIES AUTOMOC ON)

target_link_libraries(version_help_widget_tests PRIVATE
  version_help::widget
  Qt${QT_VERSION_MAJOR}::Test
)

add_test(NAME version_help_widget_tests COMMAND version_help_widget_tests)
set_tests_properties(version_help_widget_tests PROPERTIES
  ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
)
