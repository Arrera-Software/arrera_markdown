cmake_minimum_required(VERSION 3.19)
project(arrera_markdown VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)

include(GNUInstallDirs)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../Arrera_qt/CMakeLists.txt")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../Arrera_qt" "${CMAKE_CURRENT_BINARY_DIR}/arrera_qt_build")
else()
    include(FetchContent)

    FetchContent_Declare(
        arrera_qt
        GIT_REPOSITORY https://github.com/Arrera-Librairy/Arrera_qt.git
        GIT_TAG v1.1.1
    )
    FetchContent_MakeAvailable(arrera_qt)
endif()

find_package(Qt6 REQUIRED COMPONENTS
    Gui
    Network
    PrintSupport
    WebSockets
    Widgets
)

qt_standard_project_setup()

qt_add_executable(arrera_markdown WIN32 MACOSX_BUNDLE
    editor/markdowneditor.cpp editor/markdowneditor.h
    editor/markdownhighlighter.cpp editor/markdownhighlighter.h
    librairy/csetting.cpp librairy/csetting.h
    librairy/csocketclient.cpp librairy/csocketclient.h
    librairy/manage_template.cpp librairy/manage_template.h
    main.cpp
    main_gui/gui_create.cpp main_gui/gui_create.h main_gui/gui_create.ui
    main_gui/gui_markdown.cpp main_gui/gui_markdown.h main_gui/gui_markdown.ui
    updater/ctigerdemon.cpp updater/ctigerdemon.h
)

if(APPLE)
    set(MACOSX_BUNDLE_ICON_FILE arrera_markdown.icns)
    set_source_files_properties(asset/arrera_markdown.icns PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(arrera_markdown PRIVATE asset/arrera_markdown.icns)
    set_target_properties(arrera_markdown PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/asset/Info.plist.in"
        MACOSX_BUNDLE_GUI_IDENTIFIER "fr.arrera-software.arrera-markdown"
        MACOSX_BUNDLE_BUNDLE_NAME "Arrera Markdown"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    )
endif()

if(WIN32)
    target_sources(arrera_markdown PRIVATE asset/windows/arrera_markdown.rc)
endif()

target_include_directories(arrera_markdown PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(arrera_markdown PRIVATE
    Qt::Core
    Qt::Gui
    Qt::Network
    Qt::PrintSupport
    Qt::WebSockets
    Qt::Widgets
    Arrera::Qt
)

if(MSVC)
    target_compile_options(arrera_markdown PRIVATE /utf-8)
endif()

if(WIN32)
    if(TARGET Qt6::windeployqt)
        add_custom_command(TARGET arrera_markdown POST_BUILD
            COMMAND $<TARGET_FILE:Qt6::windeployqt>
                --no-translations
                --no-system-d3d-compiler
                --no-opengl-sw
                "$<TARGET_FILE:arrera_markdown>"
            COMMENT "Deploying Qt runtime dependencies with windeployqt..."
        )
    else()
        find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${Qt6_DIR}/../../../bin")
        if(WINDEPLOYQT_EXECUTABLE)
            add_custom_command(TARGET arrera_markdown POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                    --no-translations
                    --no-system-d3d-compiler
                    --no-opengl-sw
                    "$<TARGET_FILE:arrera_markdown>"
                COMMENT "Deploying Qt runtime dependencies with windeployqt..."
            )
        endif()
    endif()
endif()


# Resources:
set(resource_resource_files
    "asset/icon_linux.png"
    "asset/icon_mac.png"
)

qt_add_resources(arrera_markdown "resource"
    PREFIX
        "/icone"
    BASE
        "asset"
    FILES
        ${resource_resource_files}
)
set(resource_icone_light_files
    "asset/icone_light/add.png"
    "asset/icone_light/case.png"
    "asset/icone_light/citation.png"
    "asset/icone_light/close.png"
    "asset/icone_light/code.png"
    "asset/icone_light/correction.png"
    "asset/icone_light/down.png"
    "asset/icone_light/export_markdown.png"
    "asset/icone_light/gras.png"
    "asset/icone_light/italic.png"
    "asset/icone_light/left.png"
    "asset/icone_light/ligne.png"
    "asset/icone_light/link.png"
    "asset/icone_light/list_num.png"
    "asset/icone_light/list_puce.png"
    "asset/icone_light/open.png"
    "asset/icone_light/print.png"
    "asset/icone_light/redo.png"
    "asset/icone_light/right.png"
    "asset/icone_light/save.png"
    "asset/icone_light/settings.png"
    "asset/icone_light/souligner.png"
    "asset/icone_light/space.png"
    "asset/icone_light/tableau.png"
    "asset/icone_light/template.png"
    "asset/icone_light/top.png"
    "asset/icone_light/undo.png"
)

qt_add_resources(arrera_markdown "resource_icone_light"
    PREFIX
        "/icone_light"
    BASE
        "asset/icone_light"
    FILES
        ${resource_icone_light_files}
)

set(resource_icone_dark_files
    "asset/icone_dark/add.png"
    "asset/icone_dark/case.png"
    "asset/icone_dark/citation.png"
    "asset/icone_dark/close.png"
    "asset/icone_dark/code.png"
    "asset/icone_dark/correction.png"
    "asset/icone_dark/down.png"
    "asset/icone_dark/export_markdown.png"
    "asset/icone_dark/gras.png"
    "asset/icone_dark/italic.png"
    "asset/icone_dark/left.png"
    "asset/icone_dark/ligne.png"
    "asset/icone_dark/link.png"
    "asset/icone_dark/list_num.png"
    "asset/icone_dark/list_puce.png"
    "asset/icone_dark/open.png"
    "asset/icone_dark/print.png"
    "asset/icone_dark/redo.png"
    "asset/icone_dark/right.png"
    "asset/icone_dark/save.png"
    "asset/icone_dark/settings.png"
    "asset/icone_dark/souligner.png"
    "asset/icone_dark/space.png"
    "asset/icone_dark/tableau.png"
    "asset/icone_dark/template.png"
    "asset/icone_dark/top.png"
    "asset/icone_dark/undo.png"
)

qt_add_resources(arrera_markdown "resource_icone_dark"
    PREFIX
        "/icone_dark"
    BASE
        "asset/icone_dark"
    FILES
        ${resource_icone_dark_files}
)
set(resource3_resource_files
    "asset/template/article.amd"
    "asset/template/documentation_api.amd"
    "asset/template/documentation_logiciel.amd"
    "asset/template/liste_tache.amd"
    "asset/template/note_reunion.amd"
    "asset/template/nouvelle_fonction.amd"
    "asset/template/readme_github.amd"
    "asset/template/recette_cuisine.amd"
    "asset/template/suivi_projet.amd"
)

qt_add_resources(arrera_markdown "resource3"
    PREFIX
        "/template"
    BASE
        "asset"
    FILES
        ${resource3_resource_files}
)
set(resource4_resource_files
    "asset/theme/theme_bleu_blanc.json"
)

qt_add_resources(arrera_markdown "resource4"
    PREFIX
        "/theme"
    BASE
        "asset"
    FILES
        ${resource4_resource_files}
)

install(TARGETS arrera_markdown
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(UNIX AND NOT APPLE)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/asset/linux/fr.arrera-software.arrera-markdown.desktop"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/applications"
    )
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/asset/linux/fr.arrera-software.arrera-markdown.xml"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/mime/packages"
    )
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/asset/icon_linux.png"
        DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/512x512/apps"
        RENAME "arrera_markdown.png"
    )
endif()

if(WIN32)
    install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/asset/windows/register_file_associations.ps1"
        DESTINATION "${CMAKE_INSTALL_BINDIR}"
    )
endif()

qt_generate_deploy_app_script(
    TARGET arrera_markdown
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
