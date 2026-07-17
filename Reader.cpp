#include "Reader.h"
#include <iostream>

GameReader& GameReader::Get()
{
    static GameReader instance;
    return instance;
}

void GameReader::Initialize()
{
    std::cout << "Init..." << std::endl;
    CachedWorld = SDK::UWorld::GetWorld();

    if (CachedWorld)
        std::cout << "UWorld: 0x"
        << std::hex << (uintptr_t)CachedWorld << std::endl;
    else
        std::cout << "UWorld not found!" << std::endl;
}

void GameReader::Update()
{
    CachedWorld = SDK::UWorld::GetWorld();
    if (!CachedWorld) return;

    if (!CachedWorld->OwningGameInstance) return;

    auto& players = CachedWorld->OwningGameInstance->LocalPlayers;

    if (players.Num() > 0 && players[0])
    {
        CachedController = players[0]->PlayerController;
    }
}

SDK::UWorld* GameReader::GetWorld()
{
    return CachedWorld;
}

SDK::APlayerController* GameReader::GetPlayerController()
{
    return CachedController;
}

SDK::APawn* GameReader::GetPlayerPawn()
{
    if (!CachedController) return nullptr;
    return CachedController->AcknowledgedPawn;
}

SDK::ACharacter* GameReader::GetPlayerCharacter()
{
    SDK::APawn* Pawn = GetPlayerPawn();
    if (!Pawn) return nullptr;

    if (Pawn->IsA(SDK::ACharacter::StaticClass()))
        return static_cast<SDK::ACharacter*>(Pawn);

    return nullptr;
}

SDK::FVector GameReader::GetPlayerLocation()
{
    SDK::ACharacter* Char = GetPlayerCharacter();
    if (!Char) return SDK::FVector{ 0.f, 0.f, 0.f };
    return Char->K2_GetActorLocation();
}

SDK::FRotator GameReader::GetPlayerRotation()
{
    if (!CachedController)
        return SDK::FRotator{ 0.f, 0.f, 0.f };

    return CachedController->GetControlRotation();
}

void GameReader::PrintAllActors()
{
    if (!CachedWorld) return;

    auto& Levels = CachedWorld->Levels;
    for (int i = 0; i < Levels.Num(); i++)
    {
        auto* Level = Levels[i];
        if (!Level) continue;

        auto& Actors = Level->Actors;
        for (int j = 0; j < Actors.Num(); j++)
        {
            auto* Actor = Actors[j];
            if (!Actor) continue;
            std::cout << "actors" << Actor->GetName() << std::endl;
        }
    }
}

void GameReader::PrintAllPawns()
{
    if (!CachedWorld) return;

    auto& Levels = CachedWorld->Levels;
    for (int i = 0; i < Levels.Num(); i++)
    {
        auto* Level = Levels[i];
        if (!Level) continue;

        auto& Actors = Level->Actors;
        for (int j = 0; j < Actors.Num(); j++)
        {
            auto* Actor = Actors[j];
            if (!Actor) continue;

            if (Actor->IsA(SDK::APawn::StaticClass()))
            {
                std::cout << "pawn" << Actor->GetName() << std::endl;
            }
        }
    }
}

void GameReader::PrintAllCharacters()
{
    if (!CachedWorld) return;

    auto& Levels = CachedWorld->Levels;
    for (int i = 0; i < Levels.Num(); i++)
    {
        auto* Level = Levels[i];
        if (!Level) continue;

        auto& Actors = Level->Actors;
        for (int j = 0; j < Actors.Num(); j++)
        {
            auto* Actor = Actors[j];
            if (!Actor) continue;

            if (Actor->IsA(SDK::ACharacter::StaticClass()))
            {
                auto* Char = static_cast<SDK::ACharacter*>(Actor);
                SDK::FVector Loc = Char->K2_GetActorLocation();
                std::cout << "char" << Char->GetName()
                    << " X=" << Loc.X
                    << " Y=" << Loc.Y
                    << " Z=" << Loc.Z << std::endl;
            }
        }
    }
}