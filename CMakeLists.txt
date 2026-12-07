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
        GIT_TAG v1.0.1
    )
    FetchContent_MakeAvailable(arrera_qt)
endif()

find_package(Qt6 REQUIRED COMPONENTS
    Gui
    Network
    PrintSupport
    Qml
    Quick
    QuickControls2
    QuickWidgets
    WebSockets
    Widgets
)

qt_standard_project_setup()
if(COMMAND qt_policy AND Qt6_VERSION VERSION_GREATER_EQUAL "6.8.0")
    qt_policy(SET QTP0004 NEW)
endif()

qt_add_executable(arrera_markdown WIN32 MACOSX_BUNDLE
    editor/markdowneditor.cpp editor/markdowneditor.h
    editor/markdownhighlighter.cpp editor/markdownhighlighter.h
    librairy/csetting.cpp librairy/csetting.h
    librairy/csocketclient.cpp librairy/csocketclient.h
    librairy/manage_template.cpp librairy/manage_template.h
    main.cpp
    main_gui/gui_add_table.cpp main_gui/gui_add_table.h main_gui/gui_add_table.ui
    main_gui/gui_check_orthographe.cpp main_gui/gui_check_orthographe.h main_gui/gui_check_orthographe.ui
    main_gui/gui_create.cpp main_gui/gui_create.h main_gui/gui_create.ui
    main_gui/gui_export.cpp main_gui/gui_export.h main_gui/gui_export.ui
    main_gui/gui_markdown.cpp main_gui/gui_markdown.h main_gui/gui_markdown.ui
    updater/ctigerdemon.cpp updater/ctigerdemon.h
)

set(qml_files
    asset/widget/welcome_gui.qml
    asset/widget/about_btn.qml
    asset/widget/welcome_space_setting.qml
    asset/widget/editor_menu_one.qml
    asset/widget/editor_menu_two.qml
    asset/widget/add_space_setting.qml
    asset/widget/del_space_setting.qml
    asset/widget/setting_center_page.qml
    asset/widget/welcome_add.qml
    asset/widget/welcome_view_template.qml
    asset/widget/editor_menu_three.qml
)
foreach(qml_file IN LISTS qml_files)
    get_filename_component(qml_name "${qml_file}" NAME)
    set_source_files_properties("${qml_file}" PROPERTIES
        QT_RESOURCE_ALIAS "widget/${qml_name}"
    )
endforeach()

qt_add_qml_module(arrera_markdown
    URI arrera_markdown
    VERSION ${PROJECT_VERSION}
    QML_FILES ${qml_files}
    RESOURCE_PREFIX /qml
    NO_RESOURCE_TARGET_PATH
)

# Avoid collision between executable name and QML module directory (QTBUG-98568).
if(NOT WIN32 AND NOT APPLE)
    set_property(TARGET arrera_markdown PROPERTY OUTPUT_NAME arrera_markdown_app)
endif()

if(APPLE)
    set(MACOSX_BUNDLE_ICON_FILE arrera_markdown.icns)
    set_source_files_properties(asset/arrera_markdown.icns PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(arrera_markdown PRIVATE asset/arrera_markdown.icns)
endif()

target_include_directories(arrera_markdown PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(arrera_markdown PRIVATE
    Qt::Core
    Qt::Gui
    Qt::Network
    Qt::PrintSupport
    Qt::Qml
    Qt::Quick
    Qt::QuickControls2
    Qt::QuickWidgets
    Qt::WebSockets
    Qt::Widgets
    Arrera::Qt
)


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
set(resource2_resource_files
    "asset/add_dark.png"
    "asset/add_light.png"
    "asset/code.png"
    "asset/correction_black.png"
    "asset/correction_light.png"
    "asset/export_dark.png"
    "asset/export_markdown_dark.png"
    "asset/export_markdown_light.png"
    "asset/export_pdf_dark.png"
    "asset/export_pdf_light.png"
    "asset/export_white.png"
    "asset/gras.png"
    "asset/h1.png"
    "asset/h2.png"
    "asset/h3.png"
    "asset/italic.png"
    "asset/left.png"
    "asset/ligne.png"
    "asset/open_dark.png"
    "asset/open_light.png"
    "asset/print_dark.png"
    "asset/print_white.png"
    "asset/right.png"
    "asset/settings_dark.png"
    "asset/settings_light.png"
    "asset/souligner.png"
    "asset/space_dark.png"
    "asset/space_light.png"
    "asset/tableau.png"
    "asset/template_dark.png"
    "asset/template_light.png"
)

qt_add_resources(arrera_markdown "resource2"
    PREFIX
        "/icone_gui"
    BASE
        "asset"
    FILES
        ${resource2_resource_files}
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

qt_generate_deploy_qml_app_script(
    TARGET arrera_markdown
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
    DEPLOY_USER_QML_MODULES_ON_UNSUPPORTED_PLATFORM
)
install(SCRIPT ${deploy_script})
