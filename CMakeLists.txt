cmake_minimum_required(VERSION 3.10)
project(modmenu)

# Добавляем ВСЕ файлы, которые нужны (включая бэкенды)
add_library(modmenu SHARED 
    main.cpp 
    imgui.cpp 
    imgui_draw.cpp 
    imgui_tables.cpp 
    imgui_widgets.cpp
    imgui_impl_opengl3.cpp
    imgui_impl_android.cpp
)

# Линкуем с системными библиотеками Android и GLESv3
target_link_libraries(modmenu log android GLESv3 EGL)
