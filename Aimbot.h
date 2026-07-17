#pragma once
#include "CppSDK/SDK/Engine_classes.hpp"
#include <Windows.h>
#include <cmath>
#include <string>
#include <iostream>

namespace Aimbot
{
    inline bool  enabled = false;
    inline bool  drawFOV = true;
    inline bool  lockTarget = false;
    inline float fov = 150.f;
    inline float smoothing = 1.f;    
    inline float maxDistance = 300.f;
    inline int   aimKey = VK_SHIFT;

    inline std::string targetBoneName = "Bip001-Head";
    inline int         cachedBoneIndex = -1;
    inline SDK::ACharacter* lockedTarget = nullptr;


    inline void DebugPrintBones(SDK::ACharacter* character)
    {
        if (!character || !character->Mesh) return;
        int count = character->Mesh->GetNumBones();
        if (count <= 0 || count > 500) return;

        std::cout << "\nlist bone" << std::endl;
        for (int i = 0; i < count && i < 200; i++)
            std::cout << "[" << i << "] "
            << character->Mesh->GetBoneName(i).ToString() << std::endl;
        std::cout << "." << std::endl;
    }


    inline SDK::FVector GetBonePos(SDK::ACharacter* character)
    {
        SDK::FVector zero{ 0.f, 0.f, 0.f };
        if (!character || !character->Mesh) return zero;

        if (cachedBoneIndex == -1)
        {
            int count = character->Mesh->GetNumBones();
            if (count <= 0 || count > 500) return zero;

            for (int i = 0; i < count; i++)
            {
                std::string name = character->Mesh->GetBoneName(i).ToString();
                std::string a = name, b = targetBoneName;
                for (char& c : a) c = (char)tolower((unsigned char)c);
                for (char& c : b) c = (char)tolower((unsigned char)c);
                if (a == b) { cachedBoneIndex = i; break; }
            }
        }
        if (cachedBoneIndex < 0) return zero;

        SDK::FTransform t = character->Mesh->GetSocketTransform(
            character->Mesh->GetBoneName(cachedBoneIndex),
            SDK::ERelativeTransformSpace::RTS_World);

        if (fabsf(t.Translation.X) > 2000000.f ||
            fabsf(t.Translation.Y) > 2000000.f ||
            fabsf(t.Translation.Z) > 2000000.f) return zero;

        return t.Translation;
    }


    inline float Distance3D(const SDK::FVector& a, const SDK::FVector& b)
    {
        float dx = a.X - b.X, dy = a.Y - b.Y, dz = a.Z - b.Z;
        return sqrtf(dx * dx + dy * dy + dz * dz) / 100.f;
    }

    inline float NormalizeAngle(float a)
    {
        while (a > 180.f) a -= 360.f;
        while (a < -180.f) a += 360.f;
        return a;
    }


    inline SDK::FRotator CalcAimAngles(const SDK::FVector& from, const SDK::FVector& to)
    {

        float dx = to.X - from.X;
        float dy = to.Y - from.Y;
        float dz = to.Z - from.Z;

      
        float dist2D = sqrtf(dx * dx + dy * dy);
        if (dist2D < 0.001f) dist2D = 0.001f; 

 
        float pitch = atan2f(dz, dist2D) * (180.f / 3.14159265f);
        float yaw = atan2f(dy, dx) * (180.f / 3.14159265f);

        return SDK::FRotator{ pitch, yaw, 0.f };
    }

    inline SDK::FRotator SmoothAngles(const SDK::FRotator& current,
        const SDK::FRotator& target,
        float factor)
    {
        if (factor <= 1.f) return target;

        float dPitch = NormalizeAngle(target.Pitch - current.Pitch);
        float dYaw = NormalizeAngle(target.Yaw - current.Yaw);

        return SDK::FRotator
        {
            current.Pitch + dPitch / factor,
            current.Yaw + dYaw / factor,
            0.f
        };
    }

    inline bool IsCharacterValid(SDK::ACharacter* ch)
    {
        return ch && ch->Mesh && !ch->bHidden;
    }


    inline SDK::ACharacter* FindBestTarget(
        SDK::UWorld* world,
        SDK::APlayerController* controller,
        SDK::APawn* localPawn,
        const SDK::FVector& camPos,
        float cx, float cy)
    {
        if (!world || !controller) return nullptr;

        SDK::ACharacter* best = nullptr;
        float bestDist = fov;

        auto& Levels = world->Levels;
        for (int li = 0; li < Levels.Num(); li++)
        {
            SDK::ULevel* level = Levels[li];
            if (!level) continue;

            auto& Actors = level->Actors;
            for (int ai = 0; ai < Actors.Num(); ai++)
            {
                SDK::AActor* actor = Actors[ai];
                if (!actor || actor == localPawn) continue;
                if (!actor->IsA(SDK::ACharacter::StaticClass())) continue;

                SDK::ACharacter* ch = static_cast<SDK::ACharacter*>(actor);
                if (!IsCharacterValid(ch)) continue;

                SDK::FVector loc = ch->K2_GetActorLocation();
                if (Distance3D(camPos, loc) > maxDistance) continue;

                SDK::FVector bonePos = GetBonePos(ch);
                if (bonePos.X == 0.f && bonePos.Y == 0.f && bonePos.Z == 0.f)
                {
                    bonePos = loc; bonePos.Z += 80.f;
                }

                SDK::FVector2D screen{};
                if (!controller->ProjectWorldLocationToScreen(bonePos, &screen, true))
                    continue;

                float dx = screen.X - cx;
                float dy = screen.Y - cy;
                float d = sqrtf(dx * dx + dy * dy);

                if (d < bestDist)
                {
                    bestDist = d;
                    best = ch;
                }
            }
        }
        return best;
    }

    inline void DrawFOVCircle(SDK::UCanvas* canvas)
    {
        if (!canvas) return;
        float cx = canvas->ClipX / 2.f;
        float cy = canvas->ClipY / 2.f;
        if (cx <= 0.f || cy <= 0.f) return;

        int seg = 64;
        float step = (3.14159265f * 2.f) / (float)seg;

        bool active = (GetAsyncKeyState(aimKey) & 0x8000) != 0;
        SDK::FLinearColor color = active
            ? SDK::FLinearColor{ 1.f, 0.2f, 0.2f, 0.8f }
        : SDK::FLinearColor{ 1.f, 1.f, 1.f, 0.25f };

        for (int i = 0; i < seg; i++)
        {
            float a1 = i * step, a2 = (i + 1) * step;
            SDK::FVector2D p1{ cx + cosf(a1) * fov, cy + sinf(a1) * fov };
            SDK::FVector2D p2{ cx + cosf(a2) * fov, cy + sinf(a2) * fov };
            canvas->K2_DrawLine(p1, p2, 1.f, color);
        }
    }


    inline void Update(SDK::UCanvas* canvas,
        SDK::APlayerController* controller,
        SDK::UWorld* world)
    {
        if (!controller || !world) return;
        if (drawFOV && canvas) DrawFOVCircle(canvas);
        if (!enabled) return;

        bool keyHeld = (GetAsyncKeyState(aimKey) & 0x8000) != 0;
        if (!keyHeld)
        {
            lockedTarget = nullptr;
            cachedBoneIndex = -1;
            return;
        }

        SDK::FVector  camPos{};
        SDK::FRotator camRot{};

        if (controller->PlayerCameraManager)
        {
            camPos = controller->PlayerCameraManager->GetCameraLocation();
            camRot = controller->PlayerCameraManager->GetCameraRotation();
        }
        else
        {
            camRot = controller->GetControlRotation();
            if (controller->AcknowledgedPawn)
                camPos = controller->AcknowledgedPawn->K2_GetActorLocation();
        }

        if (fabsf(camPos.X) > 2000000.f) return;

        float cx = canvas ? canvas->ClipX / 2.f : 960.f;
        float cy = canvas ? canvas->ClipY / 2.f : 540.f;

        SDK::APawn* localPawn = controller->AcknowledgedPawn;

        if (lockedTarget && !IsCharacterValid(lockedTarget))
        {
            lockedTarget = nullptr;
            cachedBoneIndex = -1;
        }

        if (lockTarget && lockedTarget)
        {
            SDK::FVector headPos = GetBonePos(lockedTarget);
            if (headPos.X == 0.f && headPos.Y == 0.f && headPos.Z == 0.f)
            {
                headPos = lockedTarget->K2_GetActorLocation();
                headPos.Z += 80.f;
            }

            SDK::FVector2D screen{};
            bool inFov = false;
            if (controller->ProjectWorldLocationToScreen(headPos, &screen, true))
            {
                float d = sqrtf((screen.X - cx) * (screen.X - cx) +
                    (screen.Y - cy) * (screen.Y - cy));
                if (d <= fov) inFov = true;
            }
            if (!inFov) { lockedTarget = nullptr; cachedBoneIndex = -1; }
        }
        else
        {
            SDK::ACharacter* newTarget = FindBestTarget(
                world, controller, localPawn, camPos, cx, cy);
            if (newTarget != lockedTarget) cachedBoneIndex = -1;
            lockedTarget = newTarget;
        }

        if (!lockedTarget) return;

        SDK::FVector headPos = GetBonePos(lockedTarget);
        if (headPos.X == 0.f && headPos.Y == 0.f && headPos.Z == 0.f)
        {
            headPos = lockedTarget->K2_GetActorLocation();
            headPos.Z += 80.f;
        }
        if (fabsf(headPos.X) > 2000000.f) return;

        SDK::FRotator targetAngles = CalcAimAngles(camPos, headPos);
        SDK::FRotator newAngles = SmoothAngles(camRot, targetAngles, smoothing);

        controller->SetControlRotation(newAngles);
    }
}