# --- Version ------------------------------------------------------------
# CMakeLists.txt 0.0.2

# --- Version history ----------------------------------------------------
# v0.0.2: Initial release

qt_add_executable(chrono_quick_example main.cpp)
qt_add_qml_module(chrono_quick_example URI Chrono.QuickExample VERSION 1.0 QML_FILES Main.qml
    OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/qml/Chrono/QuickExample")
target_link_libraries(chrono_quick_example PRIVATE chrono_quick chrono_quickplugin)
