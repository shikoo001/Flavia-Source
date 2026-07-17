#include <Windows.h>
#include <iostream>
#include <thread>
#include <vector>
#include <string>

#include "Reader.h"
#include "drawing.hpp"
#include "ZeroGUI.h"
#include "Aimbot.h"
#include "NoRecoil.h"

int POST_RENDER_INDEX = 100;

using tPostRender = void(__thiscall*)(SDK::UGameViewportClient*, SDK::UCanvas*);
tPostRender oPostRender = nullptr;

namespace CheatState
{
    bool           menu_open = true;
    SDK::FVector2D menu_pos = { 50.f, 30.f };
    int            active_tab = 0;

    bool  esp_enable = false;
    bool  esp_box = true;
    bool  esp_name = true;
    bool  esp_distance = true;
    bool  esp_health = false;
    float esp_max_dist = 500.f;

    bool  aimbot_enable = false;
    bool  aimbot_draw_fov = true;
    bool  aimbot_lock = false;
    float aimbot_fov = 150.f;
    float aimbot_smooth = 1.f;
    float aimbot_max_dist = 300.f;
    int   aimbot_key = VK_SHIFT;
    char  aimbot_bone[64] = "Bip001-Head";

    bool  no_recoil = false;
    bool  no_recoil_debug = false;
}


void DrawESP(SDK::UCanvas* canvas, SDK::APlayerController* controller)
{
    if (!canvas || !controller) return;

    SDK::UWorld* world = GameReader::Get().GetWorld();
    if (!world) return;

    SDK::APawn* localPawn = GameReader::Get().GetPlayerPawn();
    SDK::FVector playerLoc = GameReader::Get().GetPlayerLocation();

    auto& Levels = world->Levels;
    int lc = Levels.Num();
    if (lc <= 0 || lc > 256) return;

    for (int li = 0; li < lc; li++)
    {
        SDK::ULevel* level = Levels[li];
        if (!level) continue;

        auto& Actors = level->Actors;
        int ac = Actors.Num();
        if (ac <= 0 || ac > 100000) continue;

        for (int ai = 0; ai < ac; ai++)
        {
            SDK::AActor* actor = Actors[ai];
            if (!actor || actor == localPawn) continue;
            if (!actor->IsA(SDK::ACharacter::StaticClass())) continue;

            SDK::ACharacter* ch = static_cast<SDK::ACharacter*>(actor);
            if (!ch->Mesh || ch->bHidden) continue;

            SDK::FVector loc = ch->K2_GetActorLocation();
            float dx = loc.X - playerLoc.X;
            float dy = loc.Y - playerLoc.Y;
            float dz = loc.Z - playerLoc.Z;
            float dist = sqrtf(dx * dx + dy * dy + dz * dz) / 100.f;

            if (dist > CheatState::esp_max_dist) continue;

            float bx, by, bw, bh;
            if (!drawing::GetCharacterBounds(ch, controller, bx, by, bw, bh)) continue;

            SDK::FLinearColor boxColor = { 1.f, 0.3f, 0.3f, 1.f };
            if (ch == Aimbot::lockedTarget)
                boxColor = { 0.f, 1.f, 0.2f, 1.f };

            if (CheatState::esp_box)
                drawing::DrawCornerBox(canvas, bx, by, bw, bh, boxColor, 1.5f);

            if (CheatState::esp_name)
            {
                std::string name = ch->GetName();
                if (name.length() > 20) name = name.substr(0, 20);
                drawing::DrawName(canvas,
                    { bx + bw / 2.f, by - 16.f },
                    name, { 1.f, 0.4f, 0.4f, 1.f });
            }

            if (CheatState::esp_distance)
                drawing::DrawDistance(canvas,
                    { bx + bw / 2.f, by + bh + 2.f },
                    dist, { 0.9f, 0.9f, 0.f, 1.f });
        }
    }
}


void __fastcall hPostRender(SDK::UGameViewportClient* viewport,
    SDK::UCanvas* canvas)
{
    if (canvas)
    {
        ZeroGUI::SetupCanvas(canvas);
        GameReader::Get().Update();
        globals::MyController = GameReader::Get().GetPlayerController();
        ZeroGUI::Input::Handle();


        if (GetAsyncKeyState(VK_INSERT) & 1)
            CheatState::menu_open = !CheatState::menu_open;


        Aimbot::enabled = CheatState::aimbot_enable;
        Aimbot::drawFOV = CheatState::aimbot_draw_fov;
        Aimbot::lockTarget = CheatState::aimbot_lock;
        Aimbot::fov = CheatState::aimbot_fov;
        Aimbot::smoothing = CheatState::aimbot_smooth;
        Aimbot::maxDistance = CheatState::aimbot_max_dist;
        Aimbot::aimKey = CheatState::aimbot_key;
        Aimbot::targetBoneName = std::string(CheatState::aimbot_bone);


        NoRecoil::enabled = CheatState::no_recoil;
        NoRecoil::debugPrint = CheatState::no_recoil_debug;
        NoRecoil::Update(globals::MyController);


        if (CheatState::esp_enable)
            DrawESP(canvas, globals::MyController);


        Aimbot::Update(canvas, globals::MyController,
            GameReader::Get().GetWorld());

        if (ZeroGUI::Window(
            "Flavia v1.0  |  May 2/06/2026  |  IF YOU WERE SOLD IT, YOU WERE SCAMMED!!!!!",
            &CheatState::menu_pos,
            { 480.f, 560.f },
            CheatState::menu_open))
        {

            const float tabW = 100.f;
            const float tabH = 28.f;

            const char* tabNames[] = { "ESP", "Aimbot", "Misc", "Settings" };
            for (int t = 0; t < 4; t++)
            {
                if (t > 0) ZeroGUI::SameLine();

                if (CheatState::active_tab == t)
                    ZeroGUI::drawFilledRect(
                        { CheatState::menu_pos.X + 10.f + (tabW + 4.f) * t,
                          CheatState::menu_pos.Y + 35.f },
                        tabW, tabH,
                        { 0.18f, 0.48f, 0.9f, 1.f });

                if (ZeroGUI::Button(tabNames[t], { tabW, tabH }))
                    CheatState::active_tab = t;
            }

            ZeroGUI::Text("");


            switch (CheatState::active_tab)
            {

            case 0:
            {
                ZeroGUI::Checkbox("Enable ESP", &CheatState::esp_enable);
                ZeroGUI::Checkbox("Corner Box", &CheatState::esp_box);
                ZeroGUI::Checkbox("Name", &CheatState::esp_name);
                ZeroGUI::Checkbox("Distance", &CheatState::esp_distance);
                ZeroGUI::Checkbox("Health Bar", &CheatState::esp_health);
                ZeroGUI::SliderFloat("Max Distance",
                    &CheatState::esp_max_dist, 50.f, 2000.f, "%.0f m");
                break;
            }


            case 1:
            {
                ZeroGUI::Checkbox("Enable Aimbot", &CheatState::aimbot_enable);
                ZeroGUI::Checkbox("Show FOV", &CheatState::aimbot_draw_fov);
                ZeroGUI::Checkbox("Lock Target", &CheatState::aimbot_lock);
                ZeroGUI::SliderFloat("FOV",
                    &CheatState::aimbot_fov, 30.f, 500.f, "%.0f px");
                ZeroGUI::SliderFloat("Smooth",
                    &CheatState::aimbot_smooth, 1.f, 20.f, "%.1f");
                ZeroGUI::SliderFloat("Max Distance",
                    &CheatState::aimbot_max_dist, 50.f, 1000.f, "%.0f m");
                break;
            }


            case 2:
            {
                ZeroGUI::Checkbox("No Recoil", &CheatState::no_recoil);
                break;
            }

            case 3:
            {
                ZeroGUI::Text("Menu:   INSERT");
                ZeroGUI::Text("Aimbot: SHIFT (hold)");
                ZeroGUI::Text("");
                break;
            }
            }
        }

        ZeroGUI::Render();
        ZeroGUI::Draw_Cursor(CheatState::menu_open);
    }

    if (oPostRender)
        oPostRender(viewport, canvas);
}


void FindDefaultFont()
{
    SDK::UObject* fontObj =
        SDK::UObject::FindObject<SDK::UFont>("Font Roboto.Roboto");
    if (!fontObj)
        fontObj = SDK::UObject::FindObject<SDK::UFont>(
            "Font RobotoDistanceField.RobotoDistanceField");

    if (fontObj)
        globals::defaultFont = static_cast<SDK::UFont*>(fontObj);
}

bool InstallPostRenderHook()
{
    SDK::UWorld* world = GameReader::Get().GetWorld();
    if (!world || !world->OwningGameInstance) return false;

    auto& lp = world->OwningGameInstance->LocalPlayers;
    if (lp.Num() == 0 || !lp[0]) return false;

    SDK::UGameViewportClient* vpc = lp[0]->ViewportClient;
    if (!vpc) return false;

    void** vtable = *reinterpret_cast<void***>(vpc);

    DWORD old = 0, unused = 0;
    if (!VirtualProtect(&vtable[POST_RENDER_INDEX],
        sizeof(void*),
        PAGE_EXECUTE_READWRITE, &old))
        return false;

    oPostRender = reinterpret_cast<tPostRender>(vtable[POST_RENDER_INDEX]);
    vtable[POST_RENDER_INDEX] = reinterpret_cast<void*>(&hPostRender);

    VirtualProtect(&vtable[POST_RENDER_INDEX], sizeof(void*), old, &unused);
    return true;
}


DWORD WINAPI MainThread(HMODULE hModule)
{
    while (!GameReader::Get().GetWorld())
    {
        GameReader::Get().Initialize();
        Sleep(500);
    }

    while (true)
    {
        GameReader::Get().Update();
        auto* w = GameReader::Get().GetWorld();
        if (w && w->OwningGameInstance &&
            w->OwningGameInstance->LocalPlayers.Num() > 0 &&
            w->OwningGameInstance->LocalPlayers[0])
            break;
        Sleep(500);
    }

    FindDefaultFont();


    {
        auto* w = GameReader::Get().GetWorld();
        if (w && w->OwningGameInstance &&
            w->OwningGameInstance->LocalPlayers.Num() > 0 &&
            w->OwningGameInstance->LocalPlayers[0])
        {
            auto* vpc = w->OwningGameInstance->LocalPlayers[0]->ViewportClient;
            if (vpc)
            {
                void** vtable = *(void***)vpc;
                auto* fn = SDK::UObject::FindObject<SDK::UFunction>(
                    "Function Engine.GameViewportClient.PostRender");
                if (fn)
                {
                    void* addr = reinterpret_cast<void*>(fn->ExecFunction);
                    if (addr)
                    {
                        for (int i = 0; i < 150; i++)
                        {
                            if (vtable[i] == addr)
                            {
                                POST_RENDER_INDEX = i;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    while (!InstallPostRenderHook())
    {
        Sleep(1000);
        GameReader::Get().Update();
    }

    return 0;
}


BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0,
            reinterpret_cast<LPTHREAD_START_ROUTINE>(MainThread),
            hModule, 0, nullptr);
    }
    return TRUE;
}