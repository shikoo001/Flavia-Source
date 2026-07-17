#pragma once
#include "CppSDK/SDK/Engine_classes.hpp"
#include "CppSDK/SDK/PMGame_classes.hpp"
#include <iostream>

namespace NoRecoil
{
    inline bool  enabled = false;
    inline bool  debugPrint = false;
    inline bool  limitsPatched = false;
    inline void* lastWeaponPtr = nullptr;


    inline SDK::UCyWeaponManagerComponent* GetInventoryComponent(
        SDK::APMCharacter* character)
    {
        if (!character) return nullptr;

        // Ищем UFunction в SDK
        static SDK::UFunction* func = nullptr;
        if (!func)
        {
            func = SDK::UObject::FindObject<SDK::UFunction>(
                "Function PMGame.CyCharacterBase.GetInventoryComponent");

            if (!func)
            {
                if (debugPrint)
                    std::cout << "GetInventoryComponent function not found!\n";
                return nullptr;
            }
        }


        struct {
            SDK::UCyWeaponManagerComponent* ReturnValue;
        } params{};


        character->ProcessEvent(func, &params);

        return params.ReturnValue;
    }

    inline SDK::ACyWeaponBase* GetCurrentWeapon(
        SDK::UCyWeaponManagerComponent* manager)
    {
        if (!manager) return nullptr;

        static SDK::UFunction* func = nullptr;
        if (!func)
        {
            func = SDK::UObject::FindObject<SDK::UFunction>(
                "Function PMGame.CyWeaponManagerBaseComponent.GetCurrentWeapon");

            if (!func)
            {
                if (debugPrint)
                    std::cout << "GetCurrentWeapon function not found!\n";
                return nullptr;
            }
        }

        struct {
            SDK::ACyWeaponBase* ReturnValue;
        } params{};

        manager->ProcessEvent(func, &params);

        return params.ReturnValue;
    }

    inline SDK::UCyFireComponent* GetFireComponent(
        SDK::APlayerController* controller)
    {
        if (!controller) return nullptr;

        auto* pawn = controller->AcknowledgedPawn;
        if (!pawn) return nullptr;

        auto* character = static_cast<SDK::APMCharacter*>(pawn);
        if (!character) return nullptr;


        auto* weaponManager = GetInventoryComponent(character);
        if (!weaponManager) return nullptr;


        auto* weapon = GetCurrentWeapon(weaponManager);
        if (!weapon) return nullptr;

        auto* attackComp = weapon->AttackComponent;
        if (!attackComp) return nullptr;

        if (!attackComp->IsA(SDK::UCyFireComponent::StaticClass()))
            return nullptr;

        return static_cast<SDK::UCyFireComponent*>(attackComp);
    }

 
    inline void ZeroScalable(SDK::FScalableFloat& sf)
    {
        sf.Value = 0.f;
    }


    inline void ApplyDynamic(SDK::FCyRecoilProcessor* rp)
    {
        if (!rp) return;

        rp->CurrentPitchRecoil = 0.f;
        rp->CurrentYawRecoil = 0.f;
        rp->CurrentPitchRecoilModifier = 0.f;
        rp->CurrentYawRecoilModifier = 0.f;
        rp->CurrentPitchRecoilTotal = 0.f;
        rp->CurrentYawRecoilTotal = 0.f;

        rp->CameraDeltaRotation = SDK::FRotator{ 0.f, 0.f, 0.f };
        rp->PendingRecoveryRotation = SDK::FRotator{ 0.f, 0.f, 0.f };
    }


    inline void PatchLimits(SDK::FCyRecoilProcessor* rp)
    {
        if (!rp) return;

        ZeroScalable(rp->PitchRecoilLower);
        ZeroScalable(rp->PitchRecoilHigher);
        ZeroScalable(rp->PitchRecoilModifier);
        ZeroScalable(rp->PitchRecoilModifierLimit);
        ZeroScalable(rp->PitchRecoilScale);
        ZeroScalable(rp->PitchRecoilUpperLimit);
        ZeroScalable(rp->PitchAimAssistRecoilScale);

        ZeroScalable(rp->YawRecoilLower);
        ZeroScalable(rp->YawRecoilHigher);
        ZeroScalable(rp->YawRecoilModifier);
        ZeroScalable(rp->YawRecoilModifierLimit);
        ZeroScalable(rp->YawRecoilUpperLimit);
        ZeroScalable(rp->YawRecoilSteeringProbabilityBase);
        ZeroScalable(rp->YawRecoilSteeringModifier);
        ZeroScalable(rp->YawAimAssistRecoilScale);
    }


    inline void PatchAllModes(SDK::UCyFireComponent* fireComp)
    {
        if (!fireComp) return;

        PatchLimits(&fireComp->RecoilProcessor);

        auto& map = fireComp->RecoilProcessorMap;
        for (int i = 0; i < map.Num(); i++)
        {
            if (!map.IsValidIndex(i)) continue;
            PatchLimits(&map[i].Value());
        }
    }


    inline void ResetState()
    {
        limitsPatched = false;
        lastWeaponPtr = nullptr;
    }


    inline void Update(SDK::APlayerController* controller)
    {
        if (!enabled)
        {
            ResetState();
            return;
        }

        SDK::UCyFireComponent* fireComp = GetFireComponent(controller);
        if (!fireComp)
        {
            if (limitsPatched) ResetState();
            return;
        }

        void* currentPtr = static_cast<void*>(fireComp);
        if (currentPtr != lastWeaponPtr)
        {
            lastWeaponPtr = currentPtr;
            limitsPatched = false;

            if (debugPrint)
                std::cout << "New weapon at 0x"
                << std::hex << (uintptr_t)fireComp
                << " hehe\n";
        }

        if (!limitsPatched)
        {
            PatchAllModes(fireComp);
            limitsPatched = true;

            if (debugPrint)
                std::cout << "OK!\n";
        }

        ApplyDynamic(&fireComp->RecoilProcessor);

        auto& map = fireComp->RecoilProcessorMap;
        for (int i = 0; i < map.Num(); i++)
        {
            if (!map.IsValidIndex(i)) continue;
            ApplyDynamic(&map[i].Value());
        }
    }

} 