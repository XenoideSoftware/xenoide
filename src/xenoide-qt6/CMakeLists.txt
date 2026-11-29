set (target "xenoide-qt6")

set (sources
    "src/xenoide-qt6-main.cpp"

    "src/MainWindowQt.h"
    "src/MainWindowQt.cpp"

    "src/FindReplaceDialogQt.h"
    "src/FindReplaceDialogQt.cpp"

    "src/FileSearchDialogQt.h"
    "src/FileSearchDialogQt.cpp"

    "src/FileSearchDialogItemWidgetQt.h"
    "src/FileSearchDialogItemWidgetQt.cpp"

    "src/FolderBrowserQt.h"
    "src/FolderBrowserQt.cpp"

    "src/DocumentManagerMdiQt.h"
    "src/DocumentManagerMdiQt.cpp"

    "src/DocumentMdiSubWindowQt.h"
    "src/DocumentMdiSubWindowQt.cpp"

    "src/XeCodeEditor.h"
    "src/XeCodeEditor.cpp"
)

add_executable(${target} ${sources})

set_target_properties(${target} PROPERTIES
    AUTOMOC ON
    # AUTOUIC ON   # if you add .ui files
    # AUTORCC ON   # if you add .qrc files
)

# this ensures that Qt DLLs are available when executing the application in Visual Studio
if (WIN32)
    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND Qt6::windeployqt
                --no-translations
                --no-compiler-runtime
                "$<TARGET_FILE:${target}>"
        COMMENT "Deploying Qt runtime for ${target}"
        VERBATIM
    )
endif()

target_include_directories(${target} PRIVATE "./src")

target_link_libraries(${target} PRIVATE Qt6::Core)
target_link_libraries(${target} PRIVATE Qt6::Widgets)
target_link_libraries(${target} PRIVATE Qt6::Gui)

install (TARGETS ${target} 
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    FRAMEWORK DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
