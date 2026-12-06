cmake_minimum_required(VERSION 3.16)
project(guifw LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(GUIFW_BUILD_STATIC "Build guifw as a static library" OFF)

set(HEADERS
    stable.h

    src/core/layout/guiwidgethboxlayout.h
    src/core/layout/guiwidgetvboxlayout.h

    src/core/private/guiapplication_p.h
    src/core/private/guiframewindow_p.h
    src/core/private/guiobject_p.h
    src/core/private/guipainter_p.h
    src/core/private/guiskinmanager_p.h
    src/core/private/guiwidget_p.h
    src/core/private/guiwidgeteventdispatcher_p.h

    src/core/guidefs.h
    src/core/guiapplication.h
    src/core/guievent.h
    src/core/guiframewindow.h
    src/core/guiobject.h
    src/core/guipainter.h
    src/core/guiskinmanager.h
    src/core/guiwidget.h
    src/core/guiwidgeteventdispatcher.h
    src/core/guiwindoweventdispatcher.h

    src/utility/graphics/graphics.h
    src/utility/text/ustring.h
    src/utility/xml/xmlelement.h
    src/utility/xml/xmldocument.h
    src/utility/xml/pugixml/pugiconfig.hpp
    src/utility/xml/pugixml/pugixml.hpp

    src/widgets/private/guiimagewidget_p.h
    src/widgets/private/guilabelwidget_p.h
    src/widgets/private/guipushbutton_p.h
    src/widgets/private/guiscrollbar_p.h
    src/widgets/private/guiscrollwidget_p.h
    src/widgets/private/guisliderwidget_p.h

    src/widgets/guiimagewidget.h
    src/widgets/guilabelwidget.h
    src/widgets/guipushbutton.h
    src/widgets/guiscrollbar.h
    src/widgets/guiscrollwidget.h
    src/widgets/guisliderwidget.h

    src/xmlui/guixmlui.h
)

set(SOURCES
    stable.cpp
    src/dllmain.cpp

    src/core/layout/guiwidgethboxlayout.cpp
    src/core/layout/guiwidgetvboxlayout.cpp

    src/core/private/guiapplication_p.cpp
    src/core/private/guiframewindow_p.cpp
    src/core/private/guiobject_p.cpp
    src/core/private/guipainter_p.cpp
    src/core/private/guiskinmanager_p.cpp
    src/core/private/guiwidget_p.cpp

    src/core/guiapplication.cpp
    src/core/guievent.cpp
    src/core/guiframewindow.cpp
    src/core/guiobject.cpp
    src/core/guipainter.cpp
    src/core/guiskinmanager.cpp
    src/core/guiwidget.cpp
    src/core/guiwidgeteventdispatcher.cpp
    src/core/guiwindoweventdispatcher.cpp

    src/utility/graphics/graphics.cpp
    src/utility/text/ustring.cpp
    src/utility/xml/xmlelement.cpp
    src/utility/xml/xmldocument.cpp
    src/utility/xml/pugixml/pugixml.cpp

    src/widgets/guiimagewidget.cpp
    src/widgets/guilabelwidget.cpp
    src/widgets/guipushbutton.cpp
    src/widgets/guiscrollbar.cpp
    src/widgets/guiscrollwidget.cpp
    src/widgets/guisliderwidget.cpp

    src/xmlui/guixmlui.cpp
)

if(GUIFW_BUILD_STATIC)
    add_library(${PROJECT_NAME} STATIC ${SOURCES} ${HEADERS})
    target_compile_definitions(${PROJECT_NAME} PUBLIC BUILD_GUIFW_STATIC)
else()
    add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})
    target_compile_definitions(${PROJECT_NAME} PRIVATE BUILD_GUIFW_DECL_EXPORT)
endif()


add_definitions(
	-DUNICODE 
	-D_UNICODE 
)

target_precompile_headers(${PROJECT_NAME} PRIVATE stable.h)
target_include_directories(${PROJECT_NAME}
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_options(${PROJECT_NAME} PRIVATE
	/utf-8
	/W3
	/wd4100
	/wd4101
	/wd4996
	/permissive
	
	$<$<CXX_COMPILER_ID:MSVC>:/Zc:__cplusplus>
	$<$<CONFIG:Release>:/Od /Zi>
	$<$<CONFIG:Debug>:/Od>
)

set(OUTPUT_DIR_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/../bin/debug")
set(OUTPUT_DIR_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/../bin/release")

set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR_DEBUG}"
    ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR_DEBUG}"
    LIBRARY_OUTPUT_DIRECTORY_DEBUG "${OUTPUT_DIR_DEBUG}"

    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR_RELEASE}"
    ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR_RELEASE}"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE "${OUTPUT_DIR_RELEASE}"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
	gdiplus
	winspool
	gdi32
	comdlg32
	advapi32
	shell32
	ole32
	oleaut32
	odbc32
	odbccp32
	ws2_32
)