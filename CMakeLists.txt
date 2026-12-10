cmake_minimum_required(VERSION 3.16)

project(AlSee CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(AlSee
	src/AlSee.cpp
	src/AVApp.cpp
	src/AVView.cpp
	src/AVWnd.cpp
	src/BmEntry.cpp
	src/libalci.cpp
)

target_include_directories(AlSee PRIVATE src)

# libbe: Application, Interface, Storage and Support kits
# libtranslation: BTranslatorRoster and BBitmapStream (image loading)
# libgame: set_mouse_position()
# libtracker: BFilePanel
target_link_libraries(AlSee PRIVATE be translation game tracker)
