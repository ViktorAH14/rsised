set(APPLICATION_NAME rsised)
set(EMAIL "ermolovva@gmail.com")
# VERSION and DATE come from cmake/Version.cmake via the root CMakeLists.txt

# WIN32: GUI subsystem on Windows - no console window next to the main window
# Ignored on non-Windows platforms, so the Linux build is unaffected
qt_add_executable(rsised WIN32
    diagramscene.cpp main.cpp mainwindow.cpp rse_reader.cpp
    rse_writer.cpp svg_reader.cpp wallsetting.cpp

    diagramscene.h mainwindow.h rse_reader.h rse_writer.h
    svg_reader.h wallsetting.h

    # FORMS + RESOURCES: AUTOUIC and AUTORCC are enabled globally
    mainwindow.ui wallsetting.ui
    resource.qrc
)

# qmake equivalent: QT += core gui svg xml printsupport widgets
target_link_libraries(rsised PRIVATE
    shapes
    Qt6::Core
    Qt6::Gui
    Qt6::Svg
    Qt6::Xml
    Qt6::PrintSupport
    Qt6::Widgets
)

# --- config.h ---
# The template uses CMake-style @VAR@ placeholders and is configured
# directly into the build directory.

# DATE alias for config.h.in - Version.cmake exposes it as RSISED_DATE
set(DATE "${RSISED_DATE}")

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/config.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/config.h"
    @ONLY
)

# config.h is generated in the build directory - add it to the header search path.
target_include_directories(rsised PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")

# --- TRANSLATIONS ---
# Only the application's own translations live here.
# Library (shapes) translations are handled by the shapes target itself
# and are loaded from its embedded resources at runtime.
# On Qt >= 6.7 the generated .qm file is automatically embedded
# into the target's resources (path "/i18n/rsised_ru.qm").
qt6_add_translations(rsised
    TS_FILES i18n/rsised_ru.ts
)

# --- Windows metadata ---
# The .rc file is generated from a template so that FILEVERSION/PRODUCTVERSION
# always match the project version from cmake/Version.cmake.
if(WIN32)
    set(RSISED_VERSION_NUM_RC "${RSISED_VERSION_NUM}")
    string(REPLACE "." "," RSISED_VERSION_NUM_RC "${RSISED_VERSION_NUM_RC}")
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/rsised.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/rsised.rc"
        @ONLY
    )
    target_sources(rsised PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/rsised.rc")
endif()

# --- INSTALL RULES ---
# GUI application: only the executable is installed.
# Translations are embedded into the binary resources by qt6_add_translations
# (Qt >= 6.7) — no separate .qm installation is needed.
install(TARGETS rsised
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# --- Windows deployment: Qt runtime next to rsised.exe ---
# Runs during install/CPack: pulls Qt DLLs, plugins (platforms, imageformats,
# svg) and translations next to the executable. The MSVC runtime (vcruntime140
# etc.) is intentionally NOT handled here — InstallRequiredSystemLibraries
# in the root CMakeLists.txt already ships it.
if(WIN32)
    qt_generate_deploy_app_script(
        TARGET rsised
        OUTPUT_SCRIPT rsised_deploy_script
    )
    install(SCRIPT ${rsised_deploy_script})
endif()

# --- Desktop entry, MIME type and icons (Linux only) ---
if(UNIX AND NOT APPLE)
    configure_file(
        "${CMAKE_SOURCE_DIR}/packaging/rsised.desktop.in"
        "${CMAKE_CURRENT_BINARY_DIR}/rsised.desktop"
        @ONLY
    )
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/rsised.desktop"
            DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)

    # MIME registration for project files: file managers will recognize .rse
    # and offer RSiSed as the handler (see MimeType= in the desktop entry).
    # The xml ships as-is — the type does not depend on the project version.
    # DEB and pacman refresh the databases via hooks automatically; for a
    # manual `cmake --install` run `update-mime-database <prefix>/share/mime`
    # afterwards (documented in README).
    install(FILES "${CMAKE_SOURCE_DIR}/packaging/rsised-mime.xml"
            DESTINATION ${CMAKE_INSTALL_DATADIR}/mime/packages)

    install(DIRECTORY "${CMAKE_SOURCE_DIR}/packaging/icons/hicolor"
            DESTINATION ${CMAKE_INSTALL_DATADIR}/icons
            FILES_MATCHING
            PATTERN "*.png"
            PATTERN "*.svg")
endif()
