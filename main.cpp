#include <jni.h>
#include <android/log.h>
#include <GLES2/gl2.h>
#include <EGL/egl.h>
#include "imgui.h"
#include "imgui_impl_opengl3.h"

// Заглушка для линковщика
ImVec2 combo_arrow(10, 10);

// Переменные для режимов
int current_mode = 0; // 0 = Сток, 1 = 4:3, 2 = 5:4
bool init_done = false;
int screen_width = 0;
int screen_height = 0;

// Оригинальная функция eglSwapBuffers
EGLBoolean (*orig_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surf) = nullptr;

// Функция отрисовки меню
void DrawMenu() {
    ImGui::Begin("Avenue Visuals", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Режимы растяга");
    ImGui::Separator();
    
    if (ImGui::RadioButton("Сток", current_mode == 0)) current_mode = 0;
    if (ImGui::RadioButton("4:3", current_mode == 1)) current_mode = 1;
    if (ImGui::RadioButton("5:4", current_mode == 2)) current_mode = 2;
    
    ImGui::End();
}

// Функция отрисовки полос
void DrawBars() {
    if (current_mode == 0) return;

    ImGuiIO& io = ImGui::GetIO();
    float screen_w = io.DisplaySize.x;
    float screen_h = io.DisplaySize.y;

    float game_w = screen_h * (4.0f / 3.0f);
    float base_bar = (screen_w - game_w) / 2.0f;
    
    float bar_width = (current_mode == 2) ? base_bar * 0.8f : base_bar;
    ImU32 bar_color = IM_COL32(0, 0, 0, 255);

    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), ImVec2(bar_width, screen_h), bar_color);
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(screen_w - bar_width, 0), ImVec2(screen_w, screen_h), bar_color);
}

// Инициализация ImGui
void InitImGui() {
    if (init_done) return;
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)screen_width, (float)screen_height);
    ImGui_ImplOpenGL3_Init("#version 300 es");
    init_done = true;
}

// Хук на отрисовку
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    // Получаем размеры экрана
    eglQuerySurface(dpy, surf, EGL_WIDTH, &screen_width);
    eglQuerySurface(dpy, surf, EGL_HEIGHT, &screen_height);

    if (!init_done) {
        InitImGui();
    }

    // Начинаем кадр ImGui
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    // Рисуем меню и полосы
    DrawBars();
    DrawMenu();

    // Рендерим
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Вызываем оригинальную функцию (чтобы игра отрисовалась)
    return orig_eglSwapBuffers(dpy, surf);
}
