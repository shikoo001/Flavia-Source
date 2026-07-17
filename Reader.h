#pragma once
#include "CppSDK/SDK/Engine_classes.hpp"
#include <Windows.h>
#include <iostream>

class GameReader
{
public:
    static GameReader& Get();

    void Initialize();
    void Update();

    SDK::APlayerController* GetPlayerController();
    SDK::APawn* GetPlayerPawn();
    SDK::ACharacter* GetPlayerCharacter();
    SDK::UWorld* GetWorld();

    SDK::FVector GetPlayerLocation();
    SDK::FRotator GetPlayerRotation();

    void PrintAllActors();
    void PrintAllPawns();
    void PrintAllCharacters();

private:
    GameReader() = default;

    SDK::UWorld* CachedWorld = nullptr;
    SDK::APlayerController* CachedController = nullptr;
};