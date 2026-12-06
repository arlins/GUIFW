cmake_minimum_required(VERSION 3.16)
project(app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

add_definitions(
	-DUNICODE 
	-D_UNICODE 
)

set(HEADERS
    stable.h
    backgroundimagewidget.h
    changeskinwindow.h
    mainwindow.h
)

set(SOURCES
    stable.cpp
    appentry.cpp
    backgroundimagewidget.cpp
    changeskinwindow.cpp
    mainwindow.cpp
)

add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS})

target_precompile_headers(${PROJECT_NAME} PRIVATE stable.h)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../guifw/include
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

target_link_options(${PROJECT_NAME} PRIVATE
	/OPT:NOREF
	/OPT:NOICF
	$<$<CONFIG:Release>:/DEBUG>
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
	guifw
)