cmake_minimum_required(VERSION 3.10)
project(modmenu)

add_library(modmenu SHARED main.cpp imgui.cpp imgui_draw.cpp imgui_tables.cpp imgui_widgets.cpp)

target_link_libraries(modmenu log android GLESv2)
