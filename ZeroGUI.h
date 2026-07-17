#pragma once
#include "ZeroInput.h"
#include "CppSDK/SDK/Engine_classes.hpp"
#include <string>

// Глобальный шрифт — объявлен в drawing.hpp
namespace globals
{
    extern SDK::UFont* defaultFont;
    extern SDK::APlayerController* MyController;
}

namespace ZeroGUI
{
    // ----------------------------------------------------------
    // Вспомогательная функция
    // ----------------------------------------------------------
    inline wchar_t* s2wc(const char* c)
    {
        const size_t cSize = strlen(c) + 1;
        size_t convertedChars = 0;
        wchar_t* wc = new wchar_t[cSize];
        mbstowcs_s(&convertedChars, wc, cSize, c, _TRUNCATE);
        return wc;
    }

    // ----------------------------------------------------------
    // Цвета интерфейса
    // ----------------------------------------------------------
    namespace Colors
    {
        // Текст
        inline SDK::FLinearColor Text{ 0.85f, 0.85f, 0.85f, 1.0f };
        inline SDK::FLinearColor TextBright{ 1.0f,  1.0f,  1.0f,  1.0f };
        inline SDK::FLinearColor Text_Shadow{ 0.0f,  0.0f,  0.0f,  0.0f };
        inline SDK::FLinearColor Text_Outline{ 0.0f,  0.0f,  0.0f,  0.4f };

        // Окно
        inline SDK::FLinearColor Window_Background{ 0.10f, 0.10f, 0.10f, 1.0f };
        inline SDK::FLinearColor Window_Header{ 0.06f, 0.06f, 0.06f, 1.0f };

        // Левая панель вкладок
        inline SDK::FLinearColor Tab_Panel{ 0.08f, 0.08f, 0.08f, 1.0f };
        inline SDK::FLinearColor Tab_Idle{ 0.08f, 0.08f, 0.08f, 1.0f };
        inline SDK::FLinearColor Tab_Hovered{ 0.15f, 0.15f, 0.15f, 1.0f };
        inline SDK::FLinearColor Tab_Active{ 0.20f, 0.55f, 0.90f, 1.0f }; // синий

        // Кнопки
        inline SDK::FLinearColor Button_Idle{ 0.15f, 0.15f, 0.15f, 1.0f };
        inline SDK::FLinearColor Button_Hovered{ 0.22f, 0.22f, 0.22f, 1.0f };
        inline SDK::FLinearColor Button_Active{ 0.28f, 0.28f, 0.28f, 1.0f };

        // Чекбоксы
        inline SDK::FLinearColor Checkbox_Idle{ 0.15f, 0.15f, 0.15f, 1.0f };
        inline SDK::FLinearColor Checkbox_Hovered{ 0.22f, 0.22f, 0.22f, 1.0f };
        inline SDK::FLinearColor Checkbox_Enabled{ 0.20f, 0.55f, 0.90f, 1.0f }; // синий

        // Слайдеры
        inline SDK::FLinearColor Slider_Idle{ 0.15f, 0.15f, 0.15f, 1.0f };
        inline SDK::FLinearColor Slider_Hovered{ 0.22f, 0.22f, 0.22f, 1.0f };
        inline SDK::FLinearColor Slider_Progress{ 0.20f, 0.55f, 0.90f, 1.0f }; // синий
        inline SDK::FLinearColor Slider_Button{ 0.20f, 0.55f, 0.90f, 1.0f }; // синий
    }
    // ----------------------------------------------------------
    // Внутреннее состояние
    // ----------------------------------------------------------
    inline SDK::UCanvas* canvas = nullptr;

    inline bool          hover_element = false;
    inline SDK::FVector2D menu_pos = { 0.f, 0.f };
    inline float         offset_x = 0.f;
    inline float         offset_y = 0.f;

    inline SDK::FVector2D first_element_pos = { 0.f, 0.f };
    inline SDK::FVector2D last_element_pos = { 0.f, 0.f };
    inline SDK::FVector2D last_element_size = { 0.f, 0.f };

    inline int           current_element = -1;
    inline SDK::FVector2D current_element_pos = { 0.f, 0.f };
    inline SDK::FVector2D current_element_size = { 0.f, 0.f };
    inline int           elements_count = 0;

    inline bool  sameLine = false;
    inline bool  pushY = false;
    inline float pushYvalue = 0.f;

    // ----------------------------------------------------------
    // Инициализация холста
    // ----------------------------------------------------------
    inline void SetupCanvas(SDK::UCanvas* _canvas)
    {
        canvas = _canvas;
    }

    // ----------------------------------------------------------
    // Утилиты позиции
    // ----------------------------------------------------------
    inline SDK::FVector2D CursorPos()
    {
        POINT p;
        GetCursorPos(&p);
        return { (float)p.x, (float)p.y };
    }

    inline bool MouseInZone(SDK::FVector2D pos, SDK::FVector2D size)
    {
        SDK::FVector2D cur = CursorPos();
        return (cur.X > pos.X && cur.Y > pos.Y &&
            cur.X < pos.X + size.X && cur.Y < pos.Y + size.Y);
    }

    // ----------------------------------------------------------
    // Примитивы
    // ----------------------------------------------------------
    inline void drawFilledRect(SDK::FVector2D pos, float w, float h,
        SDK::FLinearColor color)
    {
        if (!canvas) return;
        for (float i = 0.f; i < h; i += 1.f)
            canvas->K2_DrawLine({ pos.X, pos.Y + i },
                { pos.X + w, pos.Y + i },
                1.f, color);
    }

    inline void Draw_Line(SDK::FVector2D from, SDK::FVector2D to,
        float thickness, SDK::FLinearColor color)
    {
        if (!canvas) return;
        canvas->K2_DrawLine(from, to, thickness, color);
    }

    inline void DrawFilledCircle(SDK::FVector2D pos, float r,
        SDK::FLinearColor color)
    {
        constexpr float smooth = 0.07f;
        constexpr float PI = 3.14159265f;
        for (float a = 0.f; a < 2.f * PI; a += smooth)
        {
            Draw_Line(pos,
                { pos.X + cosf(a) * r, pos.Y + sinf(a) * r },
                1.f, color);
        }
    }

    inline void DrawCircle(SDK::FVector2D pos, int radius, int numSides,
        SDK::FLinearColor color)
    {
        constexpr float PI = 3.14159265f;
        float step = PI * 2.f / numSides;
        for (float a = 0.f; a < PI * 2.f; a += step)
        {
            float x1 = radius * cosf(a) + pos.X;
            float y1 = radius * sinf(a) + pos.Y;
            float x2 = radius * cosf(a + step) + pos.X;
            float y2 = radius * sinf(a + step) + pos.Y;
            Draw_Line({ x1, y1 }, { x2, y2 }, 1.f, color);
        }
    }

    // ----------------------------------------------------------
    // Текст
    // ----------------------------------------------------------
    inline void TextLeft(const char* name, SDK::FVector2D pos,
        SDK::FLinearColor color, bool /*outline*/)
    {
        if (!canvas || !globals::defaultFont) return;
        wchar_t* wname = s2wc(name);
        canvas->K2_DrawText(
            globals::defaultFont, wname, pos,
            { 0.97f, 0.97f }, color,
            0.f, Colors::Text_Shadow,
            { pos.X + 1, pos.Y + 1 },
            false, false, true, Colors::Text_Outline);
        delete[] wname;
    }

    inline void TextCenter(const char* name, SDK::FVector2D pos,
        SDK::FLinearColor color, bool /*outline*/)
    {
        if (!canvas || !globals::defaultFont) return;
        wchar_t* wname = s2wc(name);
        canvas->K2_DrawText(
            globals::defaultFont, wname, pos,
            { 0.97f, 0.97f }, color,
            0.f, Colors::Text_Shadow,
            { pos.X + 1, pos.Y + 1 },
            true, false, true, Colors::Text_Outline);
        delete[] wname;
    }

    // ----------------------------------------------------------
    // Курсор
    // ----------------------------------------------------------
    inline void Draw_Cursor(bool toggle)
    {
        if (!toggle || !canvas) return;

        SDK::FVector2D cur = CursorPos();

        // Стрелка курсора (упрощённая)
        canvas->K2_DrawLine(cur,
            { cur.X + 35.f, cur.Y + 10.f },
            1.f, { 0.f, 0.f, 0.f, 1.f });

        for (int y = 10; y <= 30; y++)
        {
            float x = 35.f - (y - 10) * 1.f;
            if (x < 15.f) x = 15.f;
            canvas->K2_DrawLine(cur,
                { cur.X + x, cur.Y + (float)y },
                1.f, { 0.f, 0.f, 0.f, 1.f });
        }

        canvas->K2_DrawLine(
            { cur.X + 35.f, cur.Y + 10.f },
            { cur.X + 15.f, cur.Y + 30.f },
            1.f, { 0.f, 0.f, 0.f, 1.f });
    }

    // ----------------------------------------------------------
    // Layout helpers
    // ----------------------------------------------------------
    inline void SameLine() { sameLine = true; }

    inline void PushNextElementY(float y, bool from_last = true)
    {
        pushY = true;
        pushYvalue = from_last
            ? last_element_pos.Y + last_element_size.Y + y
            : y;
    }

    inline void NextColumn(float x)
    {
        offset_x = x;
        PushNextElementY(first_element_pos.Y, false);
    }

    // ----------------------------------------------------------
    // Drag-переменная для окна
    // ----------------------------------------------------------
    inline SDK::FVector2D dragPos = { 0.f, 0.f };

    // ----------------------------------------------------------
    // Window — возвращает true если открыто
    // ----------------------------------------------------------
    inline bool Window(const char* name, SDK::FVector2D* pos,
        SDK::FVector2D size, bool isOpen)
    {
        elements_count = 0;
        hover_element = false;

        if (!isOpen) return false;

        bool isHovered = MouseInZone(*pos, size);

        // Сброс перетаскивания при отпускании ЛКМ
        if (current_element != -1 && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
            current_element = -1;

        // Перетаскивание окна
        if (!hover_element)
        {
            if ((isHovered || dragPos.X != 0.f))
            {
                if (Input::IsMouseClicked(0, elements_count, true))
                {
                    SDK::FVector2D cur = CursorPos();
                    if (dragPos.X == 0.f)
                    {
                        dragPos.X = cur.X - pos->X;
                        dragPos.Y = cur.Y - pos->Y;
                    }
                    pos->X = cur.X - dragPos.X;
                    pos->Y = cur.Y - dragPos.Y;
                }
                else
                {
                    dragPos = { 0.f, 0.f };
                }
            }
        }

        // Сброс layout
        offset_x = 0.f;
        offset_y = 0.f;
        menu_pos = *pos;
        first_element_pos = { 0.f, 0.f };

        // Фон
        drawFilledRect(*pos, size.X, size.Y, Colors::Window_Background);

        // Заголовок
        drawFilledRect(*pos, size.X, 25.f, Colors::Window_Header);
        offset_y += 25.f;

        // Название окна
        SDK::FVector2D titlePos = { pos->X + size.X / 2.f, pos->Y + 12.f };
        TextCenter(name, titlePos, { 1.f, 1.f, 1.f, 1.f }, false);

        return true;
    }

    // ----------------------------------------------------------
    // Text-элемент
    // ----------------------------------------------------------
    inline void Text(const char* text, bool center = false, bool outline = false)
    {
        elements_count++;
        constexpr float size = 20.f;
        SDK::FVector2D  padding = { 10.f, 5.f };

        SDK::FVector2D pos = { menu_pos.X + padding.X + offset_x,
                               menu_pos.Y + padding.Y + offset_y };
        if (sameLine)
        {
            pos.X = last_element_pos.X + last_element_size.X + padding.X;
            pos.Y = last_element_pos.Y;
        }
        if (pushY) { pos.Y = pushYvalue; pushY = false; offset_y = pos.Y - menu_pos.Y; }

        if (!sameLine) offset_y += size + padding.Y;

        if (center) TextCenter(text, pos, Colors::Text, outline);
        else        TextLeft(text, pos, Colors::Text, outline);

        sameLine = false;
        last_element_pos = pos;
        last_element_size = { 0.f, size };
        if (first_element_pos.X == 0.f) first_element_pos = pos;
    }

    // ----------------------------------------------------------
    // Checkbox
    // ----------------------------------------------------------
    inline void Checkbox(const char* name, bool* value)
    {
        elements_count++;
        constexpr float size = 18.f;
        SDK::FVector2D  padding = { 10.f, 8.f };

        SDK::FVector2D pos = { menu_pos.X + padding.X + offset_x,
                               menu_pos.Y + padding.Y + offset_y };
        if (sameLine)
        {
            pos.X = last_element_pos.X + last_element_size.X + padding.X;
            pos.Y = last_element_pos.Y;
        }
        if (pushY) { pos.Y = pushYvalue; pushY = false; offset_y = pos.Y - menu_pos.Y; }

        bool isHovered = MouseInZone(pos, { size, size });

        // Фон чекбокса
        drawFilledRect(pos, size, size,
            isHovered ? Colors::Checkbox_Hovered : Colors::Checkbox_Idle);

        if (isHovered) hover_element = true;

        // Галочка
        if (*value)
            drawFilledRect({ pos.X + 3.f, pos.Y + 3.f },
                size - 6.f, size - 6.f,
                Colors::Checkbox_Enabled);

        // Текст
        TextLeft(name, { pos.X + size + 5.f, pos.Y + size / 2.f },
            Colors::Text, false);

        if (!sameLine) offset_y += size + padding.Y;

        sameLine = false;
        last_element_pos = pos;
        last_element_size = { size, size };
        if (first_element_pos.X == 0.f) first_element_pos = pos;

        if (isHovered && Input::IsMouseClicked(0, elements_count, false))
            *value = !*value;
    }

    // ----------------------------------------------------------
    // Button
    // ----------------------------------------------------------
    inline bool Button(const char* name, SDK::FVector2D size)
    {
        elements_count++;
        SDK::FVector2D padding = { 5.f, 8.f };

        SDK::FVector2D pos = { menu_pos.X + padding.X + offset_x,
                               menu_pos.Y + padding.Y + offset_y };
        if (sameLine)
        {
            pos.X = last_element_pos.X + last_element_size.X + padding.X;
            pos.Y = last_element_pos.Y;
        }
        if (pushY) { pos.Y = pushYvalue; pushY = false; offset_y = pos.Y - menu_pos.Y; }

        bool isHovered = MouseInZone(pos, size);

        drawFilledRect(pos, size.X, size.Y,
            isHovered ? Colors::Button_Hovered : Colors::Button_Idle);

        if (isHovered) hover_element = true;

        TextCenter(name, { pos.X + size.X / 2.f, pos.Y + size.Y / 2.f },
            Colors::Text, false);

        if (!sameLine) offset_y += size.Y + padding.Y;

        sameLine = false;
        last_element_pos = pos;
        last_element_size = size;
        if (first_element_pos.X == 0.f) first_element_pos = pos;

        return (isHovered && Input::IsMouseClicked(0, elements_count, false));
    }

    // ----------------------------------------------------------
    // SliderFloat
    // ----------------------------------------------------------
    inline void SliderFloat(const char* name, float* value,
        float min, float max,
        const char* format = "%.1f")
    {
        elements_count++;
        SDK::FVector2D slider_size = { 180.f, 7.f };
        SDK::FVector2D size = { 210.f, 45.f };
        SDK::FVector2D padding = { 10.f, 12.f };

        SDK::FVector2D pos = { menu_pos.X + padding.X + offset_x,
                               menu_pos.Y + padding.Y + offset_y };
        if (sameLine)
        {
            pos.X = last_element_pos.X + last_element_size.X + padding.X;
            pos.Y = last_element_pos.Y;
        }
        if (pushY) { pos.Y = pushYvalue; pushY = false; offset_y = pos.Y - menu_pos.Y; }

        SDK::FVector2D sliderPos = { pos.X, pos.Y + 20.f };
        bool isHovered = MouseInZone(sliderPos,
            { slider_size.X, slider_size.Y + 10.f });

        // Название
        TextLeft(name, { pos.X, pos.Y + 5.f }, Colors::Text, false);

        // Трек
        drawFilledRect(sliderPos, slider_size.X, slider_size.Y,
            isHovered ? Colors::Slider_Hovered : Colors::Slider_Idle);

        // Прогресс
        float oneP = slider_size.X / (max - min);
        float filled = oneP * (*value - min);
        drawFilledRect(sliderPos, filled, slider_size.Y, Colors::Slider_Progress);

        // Ручка
        DrawFilledCircle(
            { sliderPos.X + filled, sliderPos.Y + slider_size.Y / 2.f },
            8.f, Colors::Slider_Button);

        // Значение
        char buf[32];
        sprintf_s(buf, format, *value);
        TextCenter(buf,
            { sliderPos.X + filled, sliderPos.Y + slider_size.Y + 14.f },
            Colors::Text, false);

        // Обработка перетаскивания
        if ((isHovered || current_element == elements_count) &&
            Input::IsMouseClicked(0, elements_count, true))
        {
            current_element = elements_count;
            hover_element = true;
            float cur_x = CursorPos().X;
            *value = ((cur_x - pos.X) / slider_size.X) * (max - min) + min;
            if (*value < min) *value = min;
            if (*value > max) *value = max;
        }

        if (!sameLine) offset_y += size.Y + padding.Y;

        sameLine = false;
        last_element_pos = pos;
        last_element_size = size;
        if (first_element_pos.X == 0.f) first_element_pos = pos;
    }

    // ----------------------------------------------------------
    // SliderInt
    // ----------------------------------------------------------
    inline void SliderInt(const char* name, int* value, int min, int max)
    {
        float fval = (float)*value;
        SliderFloat(name, &fval, (float)min, (float)max, "%.0f");
        *value = (int)fval;
    }

    // ----------------------------------------------------------
    // PostRenderer (для Combobox)
    // ----------------------------------------------------------
    namespace PostRenderer
    {
        struct DrawCmd
        {
            int type = -1; // 1=rect, 2=textL, 3=textC, 4=line
            SDK::FVector2D    pos, size, from, to;
            SDK::FLinearColor color;
            char* name = nullptr;
            bool              outline = false;
            float             thickness = 1.f;
        };

        inline DrawCmd drawlist[256];

        inline void drawFilledRect(SDK::FVector2D pos, float w, float h,
            SDK::FLinearColor color)
        {
            for (int i = 0; i < 256; i++)
                if (drawlist[i].type == -1)
                {
                    drawlist[i] = {};
                    drawlist[i].type = 1;
                    drawlist[i].pos = pos;
                    drawlist[i].size = { w, h };
                    drawlist[i].color = color;
                    return;
                }
        }
        inline void TextLeft(char* name, SDK::FVector2D pos,
            SDK::FLinearColor color, bool outline)
        {
            for (int i = 0; i < 256; i++)
                if (drawlist[i].type == -1)
                {
                    drawlist[i] = {};
                    drawlist[i].type = 2;
                    drawlist[i].name = name;
                    drawlist[i].pos = pos;
                    drawlist[i].color = color;
                    drawlist[i].outline = outline;
                    return;
                }
        }
    }

    // ----------------------------------------------------------
    // Combobox
    // ----------------------------------------------------------
    inline bool comboOpen[256] = {};

    inline void Combobox(const char* name, SDK::FVector2D size,
        int* value, const char* first, ...)
    {
        elements_count++;
        SDK::FVector2D padding = { 5.f, 8.f };

        SDK::FVector2D pos = { menu_pos.X + padding.X + offset_x,
                               menu_pos.Y + padding.Y + offset_y };
        if (sameLine)
        {
            pos.X = last_element_pos.X + last_element_size.X + padding.X;
            pos.Y = last_element_pos.Y;
        }
        if (pushY) { pos.Y = pushYvalue; pushY = false; offset_y = pos.Y - menu_pos.Y; }

        bool isHovered = MouseInZone(pos, size);

        drawFilledRect(pos, size.X, size.Y,
            (isHovered || comboOpen[elements_count])
            ? Colors::Button_Hovered : Colors::Button_Idle);

        if (isHovered) hover_element = true;

        // Подпись
        TextLeft(name, { pos.X + size.X + 5.f, pos.Y + size.Y / 2.f },
            Colors::Text, false);

        // Перебираем варианты
        int num = 0;
        bool isHovered2 = false;
        SDK::FVector2D elementPos = pos;

        va_list args;
        va_start(args, first);
        for (const char* arg = first; arg != nullptr;
            arg = va_arg(args, const char*))
        {
            // Отображаем выбранный элемент на кнопке
            if (num == *value)
            {
                TextCenter(arg,
                    { pos.X + size.X / 2.f, pos.Y + size.Y / 2.f },
                    Colors::Text, false);
            }

            // Если комбо открыт — рисуем выпадающий список
            if (comboOpen[elements_count])
            {
                elementPos.Y += 25.f;
                isHovered2 = MouseInZone(elementPos, { size.X, 25.f });

                PostRenderer::drawFilledRect(
                    elementPos, size.X, 25.f,
                    isHovered2 ? Colors::Button_Hovered : Colors::Button_Idle);

                PostRenderer::TextLeft(
                    (char*)arg,
                    { elementPos.X + 5.f, elementPos.Y + 13.f },
                    Colors::Text, false);

                if (isHovered2 && Input::IsMouseClicked(0, elements_count, false))
                {
                    *value = num;
                    comboOpen[elements_count] = false;
                }
            }
            num++;
        }
        va_end(args);

        if (!sameLine) offset_y += size.Y + padding.Y;

        sameLine = false;
        last_element_pos = pos;
        last_element_size = size;
        if (first_element_pos.X == 0.f) first_element_pos = pos;

        // Открыть/закрыть
        if (isHovered && Input::IsMouseClicked(0, elements_count, false))
            comboOpen[elements_count] = !comboOpen[elements_count];

        if (!isHovered && !isHovered2 &&
            Input::IsMouseClicked(0, elements_count, false))
            comboOpen[elements_count] = false;
    }

    // ----------------------------------------------------------
    // Render (сброс PostRenderer)
    // ----------------------------------------------------------
    inline void Render()
    {
        for (int i = 0; i < 256; i++)
        {
            auto& cmd = PostRenderer::drawlist[i];
            if (cmd.type == -1) continue;

            if (cmd.type == 1) drawFilledRect(cmd.pos, cmd.size.X, cmd.size.Y, cmd.color);
            else if (cmd.type == 2) TextLeft(cmd.name, cmd.pos, cmd.color, cmd.outline);
            else if (cmd.type == 3) TextCenter(cmd.name, cmd.pos, cmd.color, cmd.outline);
            else if (cmd.type == 4) Draw_Line(cmd.from, cmd.to, cmd.thickness, cmd.color);

            cmd.type = -1;
        }
    }

} // namespace ZeroGUI