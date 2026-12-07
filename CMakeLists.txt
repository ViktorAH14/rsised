cmake_minimum_required(VERSION 3.25)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(Version)                                  # before project()!

project(RSiSed VERSION ${RSISED_VERSION_NUM} LANGUAGES CXX)

# project() has overwritten VERSION with a number — we return the full string,
# config.h.in is waiting for it.
set(VERSION "${RSISED_VERSION_FULL}")

include(CommonSettings)

# Standard install directories (bindir, libdir, includedir, datadir...),
# respects CMAKE_INSTALL_PREFIX and multi-lib layouts.
include(GNUInstallDirs)

find_package(Qt6 REQUIRED COMPONENTS
    Core Gui Widgets Svg Xml PrintSupport Core5Compat Test LinguistTools)

enable_testing()

add_subdirectory(src/libshapes)
add_subdirectory(src/rsised)

add_subdirectory(tests/auto/tst_libshapes/tst_abstractshape)
add_subdirectory(tests/auto/tst_libshapes/tst_rectshape)
add_subdirectory(tests/auto/tst_libshapes/tst_ellipseshape)
add_subdirectory(tests/auto/tst_libshapes/tst_buildingshape)
add_subdirectory(tests/auto/tst_libshapes/tst_technicsshape)
add_subdirectory(tests/auto/tst_libshapes/tst_equipmentshape)

# --- Doxygen: Doxyfile is transferred as is (without substitutions) ---
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_SOURCE_DIR}/doc/dev/dox/html"
        COMMAND ${DOXYGEN_EXECUTABLE} "${CMAKE_SOURCE_DIR}/Doxyfile"
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Generating Doxygen documentation to doc/dev/dox/html"
    )
endif()

# --- Coverage: only in the profile build ---
# The tests are run (the .gcda files appear), then the lcov/genhtml report is generated.
if(BUILD_FLAG STREQUAL "profile" AND UNIX)
    add_custom_target(coverage
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        COMMAND ${CMAKE_COMMAND} -E env
                        COV_SRC_DIR=${CMAKE_BINARY_DIR}
                        "${CMAKE_SOURCE_DIR}/scripts/run_coverage.sh"
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        DEPENDS tst_abstractshape tst_rectshape tst_ellipseshape
                tst_buildingshape tst_technicsshape tst_equipmentshape
        COMMENT "Running tests and generating coverage report"
    )
endif()
