#pragma once
#include "CppSDK/SDK/Engine_classes.hpp"
#include <string>
#include <cmath>

namespace globals
{
    inline SDK::UFont* defaultFont = nullptr;
    inline SDK::APlayerController* MyController = nullptr;
}

namespace colors
{
    inline SDK::FLinearColor White{ 1.f, 1.f, 1.f, 1.f };
    inline SDK::FLinearColor Red{ 1.f, 0.f, 0.f, 1.f };
    inline SDK::FLinearColor Green{ 0.f, 1.f, 0.f, 1.f };
    inline SDK::FLinearColor Yellow{ 1.f, 1.f, 0.f, 1.f };
    inline SDK::FLinearColor Black{ 0.f, 0.f, 0.f, 1.f };
    inline SDK::FLinearColor Cyan{ 0.f, 1.f, 1.f, 1.f };
}

namespace drawing
{

    inline void DrawText(SDK::UCanvas* canvas,
        const std::string& text,
        SDK::FVector2D pos,
        SDK::FLinearColor color,
        bool center = false)
    {
        if (!canvas || !globals::defaultFont) return;
        if (text.empty()) return;


        std::wstring wtext(text.begin(), text.end());

        SDK::FLinearColor shadow{ 0.f, 0.f, 0.f, 1.f };
        SDK::FLinearColor outline{ 0.f, 0.f, 0.f, 1.f };

        canvas->K2_DrawText(
            globals::defaultFont,
            wtext.c_str(),
            pos,
            { 1.f, 1.f },
            color,
            0.f,
            shadow,
            { pos.X + 1.f, pos.Y + 1.f },
            center,
            false,
            true,
            outline);
    }


    inline void DrawLine(SDK::UCanvas* canvas,
        SDK::FVector2D    from,
        SDK::FVector2D    to,
        SDK::FLinearColor color,
        float             thickness = 1.f)
    {
        if (!canvas) return;
        canvas->K2_DrawLine(from, to, thickness, color);
    }


    inline void DrawCornerBox(SDK::UCanvas* canvas,
        float             x, float y,
        float             w, float h,
        SDK::FLinearColor color,
        float             thickness = 1.5f)
    {
        if (!canvas) return;

        float cw = w / 5.f;
        float ch = h / 5.f;


        DrawLine(canvas, { x,     y }, { x + cw,  y }, color, thickness);
        DrawLine(canvas, { x,     y }, { x,      y + ch }, color, thickness);

        DrawLine(canvas, { x + w,   y }, { x + w - cw, y }, color, thickness);
        DrawLine(canvas, { x + w,   y }, { x + w,    y + ch }, color, thickness);

  
        DrawLine(canvas, { x,     y + h }, { x + cw,   y + h }, color, thickness);
        DrawLine(canvas, { x,     y + h }, { x,       y + h - ch }, color, thickness);


        DrawLine(canvas, { x + w,   y + h }, { x + w - cw, y + h }, color, thickness);
        DrawLine(canvas, { x + w,   y + h }, { x + w,    y + h - ch }, color, thickness);
    }


    inline void DrawHealthBar(SDK::UCanvas* canvas,
        float x, float y,
        float h,
        float health, float maxHealth)
    {
        if (!canvas || maxHealth <= 0.f) return;

        float perc = health / maxHealth;
        if (perc < 0.f) perc = 0.f;
        if (perc > 1.f) perc = 1.f;

        float barX = x - 6.f;
        float barW = 3.f;


        for (float i = 0.f; i < h; i += 1.f)
        {
            canvas->K2_DrawLine(
                { barX, y + i },
                { barX + barW, y + i },
                1.f,
                { 0.f, 0.f, 0.f, 0.6f });
        }

       
        SDK::FLinearColor hpColor;
        if (perc > 0.6f)
            hpColor = { 0.f, 1.f, 0.f, 1.f }; // green
        else if (perc > 0.3f)
            hpColor = { 1.f, 1.f, 0.f, 1.f }; // yellow
        else
            hpColor = { 1.f, 0.f, 0.f, 1.f }; // red

        float filled = h * perc;
        for (float i = 0.f; i < filled; i += 1.f)
        {
            canvas->K2_DrawLine(
                { barX, y + h - i },
                { barX + barW, y + h - i },
                1.f,
                hpColor);
        }
    }


    inline void DrawDistance(SDK::UCanvas* canvas,
        SDK::FVector2D pos,
        float          dist,
        SDK::FLinearColor color)
    {
        if (!canvas) return;
        std::string text = std::to_string((int)dist) + "m";
        DrawText(canvas, text, pos, color, true);
    }


    inline void DrawName(SDK::UCanvas* canvas,
        SDK::FVector2D    pos,
        const std::string& name,
        SDK::FLinearColor  color)
    {
        DrawText(canvas, name, pos, color, true);
    }


    inline bool GetCharacterBounds(SDK::ACharacter* character,
        SDK::APlayerController* controller,
        float& outX,
        float& outY,
        float& outW,
        float& outH)
    {
        if (!character || !controller) return false;

        SDK::FVector origin = character->K2_GetActorLocation();


        float height = 90.f;
        float width = 30.f;


        SDK::FVector points[8] = {
            {origin.X - width, origin.Y - width, origin.Z - height}, 
            {origin.X + width, origin.Y - width, origin.Z - height}, 
            {origin.X - width, origin.Y + width, origin.Z - height},
            {origin.X + width, origin.Y + width, origin.Z - height},
            {origin.X - width, origin.Y - width, origin.Z + height}, 
            {origin.X + width, origin.Y - width, origin.Z + height}, 
            {origin.X - width, origin.Y + width, origin.Z + height},
            {origin.X + width, origin.Y + width, origin.Z + height},
        };

        float minX = FLT_MAX, minY = FLT_MAX;
        float maxX = -FLT_MAX, maxY = -FLT_MAX;

        for (int i = 0; i < 8; i++)
        {
            SDK::FVector2D screen{};
            if (!controller->ProjectWorldLocationToScreen(
                points[i], &screen, true))
                return false;

            if (screen.X < minX) minX = screen.X;
            if (screen.Y < minY) minY = screen.Y;
            if (screen.X > maxX) maxX = screen.X;
            if (screen.Y > maxY) maxY = screen.Y;
        }

        outX = minX;
        outY = minY;
        outW = maxX - minX;
        outH = maxY - minY;


        if (outW < 5.f || outH < 5.f)   return false;
        if (outW > 2000.f || outH > 2000.f) return false;

        return true;
    }

} 