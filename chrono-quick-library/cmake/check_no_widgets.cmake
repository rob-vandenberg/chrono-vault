# --- Version ------------------------------------------------------------
# check_no_widgets.cmake 0.0.2

# --- Version history ----------------------------------------------------
# v0.0.2: Initial release

# Fails when anything of Qt Widgets is in the library: in its sources, or in what a program linked with it needs.
#   cmake -DSOURCES=<folder> [-DPROGRAM=<file>] -P cmake/check_no_widgets.cmake
file(GLOB_RECURSE files "${SOURCES}/*.h" "${SOURCES}/*.cpp" "${SOURCES}/*.qml" "${SOURCES}/CMakeLists.txt")
set(found "")
foreach(file IN LISTS files)
    file(STRINGS "${file}" lines REGEX
        "QtWidgets|Qt6::(Widgets|QuickWidgets|SvgWidgets)|[<\"/](QApplication|QWidget|QStyle|QDialog|QMenu|QMessageBox|QFileDialog)[>\"]|Qt\\.labs\\.platform")
    foreach(line IN LISTS lines)
        list(APPEND found "${file}: ${line}")
    endforeach()
endforeach()
if(PROGRAM)
    execute_process(COMMAND ldd "${PROGRAM}" OUTPUT_VARIABLE needed)
    if(needed MATCHES "libQt6[A-Za-z]*Widgets")
        list(APPEND found "${PROGRAM} needs Qt Widgets")
    endif()
endif()
if(found)
    list(JOIN found "\n" words)
    message(FATAL_ERROR "Qt Widgets got in:\n${words}")
endif()
