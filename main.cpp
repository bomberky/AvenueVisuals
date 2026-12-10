#include <jni.h>
#include <android/log.h>
#include <GLES2/gl2.h>
#include "imgui/imgui.h"

// Режимы: 0 = Сток (без полос), 1 = 4:3, 2 = 5:4
int current_mode = 0; 

void DrawMenu() {
    // Создаем окно меню
    ImGui::Begin("Avenue Visuals", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize);
    
    ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Режимы растяга");
    ImGui::Separator();
    
    // --- Сток (Без полос) ---
    if (ImGui::RadioButton("Сток", current_mode == 0)) { 
        current_mode = 0; 
    }
    
    // --- 4:3 (Полосы шире) ---
    if (ImGui::RadioButton("4:3", current_mode == 1)) { 
        current_mode = 1; 
    }
    
    // --- 5:4 (Полосы чуть меньше) ---
    if (ImGui::RadioButton("5:4", current_mode == 2)) { 
        current_mode = 2; 
    }
    
    ImGui::End();
}

void DrawBars() {
    // Если выбран режим Сток, просто выходим и ничего не рисуем
    if (current_mode == 0) return; 

    ImGuiIO& io = ImGui::GetIO();
    float screen_w = io.DisplaySize.x;
    float screen_h = io.DisplaySize.y;

    // Высчитываем базовую ширину полосы для 4:3
    // game_w = ширина игры в формате 4:3
    float game_w = screen_h * (4.0f / 3.0f);
    float base_bar = (screen_w - game_w) / 2.0f;
    
    float bar_width = base_bar;
    
    // Если выбран 5:4, делаем полосы на 20% меньше (картинка расширяется)
    if (current_mode == 2) {
        bar_width = base_bar * 0.8f;
    }

    // Рисуем левую и правую полосы (чистый черный цвет, 255 альфа)
    // Функция GetBackgroundDrawList() рисует поверх игры в тот же кадр
    ImU32 bar_color = IM_COL32(0, 0, 0, 255);

    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), ImVec2(bar_width, screen_h), bar_color);
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(screen_w - bar_width, 0), ImVec2(screen_w, screen_h), bar_color);
}
