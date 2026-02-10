#include "RansumRaidManager.h"
#include "RansumProperty.h"
#include "RansumCop.h"
#include "NavigationSystem.h"
#include "AI/NavigationSystemBase.h"
#include "AI/NavigationSystemBase.h"
#include "Engine/World.h"
#include "RansumPlayerState.h"
#include "GameFramework/PlayerState.h"
#include "RansumPlayerController.h"
#include "RansumSkillComponent.h"

ARansumRaidManager::ARansumRaidManager()
{
	PrimaryActorTick.bCanEverTick = false;
    
    // Default to RansumCop if available, otherwise User sets in BP
    static ConstructorHelpers::FClassFinder<APawn> CopBP(TEXT("/Game/ThirdPerson/Blueprints/BP_RansumCop"));
    if (CopBP.Class)
    {
        RaiderClass = CopBP.Class;
    }
}

void ARansumRaidManager::BeginPlay()
{
	Super::BeginPlay();
}

void ARansumRaidManager::StartRaid(ARansumProperty* TargetProperty, int32 Difficulty)
{
    if (!TargetProperty || !RaiderClass) return;

    if (bRaidActive)
    {
        UE_LOG(LogTemp, Warning, TEXT("Raid already active! Cannot start new raid."));
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("Starting Raid on %s with Difficulty %d"), *TargetProperty->GetName(), Difficulty);

    bRaidActive = true;
    ActiveRaidProperty = TargetProperty;
    
    // Calculate count
    TotalRaiders = Difficulty * 2; 
    RaidersRemaining = TotalRaiders;
    
    for (int32 i = 0; i < TotalRaiders; i++)
    {
        SpawnRaider(TargetProperty->GetActorLocation(), TargetProperty);
    }
}

void ARansumRaidManager::SpawnRaider(FVector TargetLocation, ARansumProperty* RaidTargetProperty)
{
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    FVector SpawnLoc = FVector::ZeroVector;
    bool bFoundLoc = false;

    if (NavSys)
    {
        FNavLocation Result;
        // Spawn 1000-2000 units away from Target
        if (NavSys->GetRandomPointInNavigableRadius(TargetLocation, 2000.0f, Result))
        {
            // Simple check to ensure we aren't TOO close
            float Dist = FVector::Dist(Result.Location, TargetLocation);
            if (Dist > 1000.0f)
            {
                SpawnLoc = Result.Location;
                bFoundLoc = true;
            }
        }
    }
    else
    {
        // Fallback for tests or no-navmesh
        SpawnLoc = TargetLocation + FVector(1500.0f, 0.0f, 100.0f);
        bFoundLoc = true;
    }

    if (bFoundLoc)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        
        APawn* Raider = GetWorld()->SpawnActor<APawn>(RaiderClass, SpawnLoc, FRotator::ZeroRotator, Params);

        if (Raider)
        {
            if (ARansumCop* Cop = Cast<ARansumCop>(Raider))
            {
                Cop->SetRaidTarget(RaidTargetProperty);
                
                // Bind OnDestroyed or similar to track death?
                // Ideally Cop creates a delegate or GameMode notifies us.
                // For this implementation, let's assume GameMode calls OnRaiderKilled via an event.
                // Or easier: Bind to OnDestroyed here? 
                // A better way is binding to OnEndPlay or custom delegate if RansumCop has one.
                // Let's assume RansumCop has a OnDeath delegate we can bind to or we rely on GameMode::OnActorKilled.
            }
            UE_LOG(LogTemp, Log, TEXT("Raider Spawned at %s"), *SpawnLoc.ToString());
        }
    }
}

void ARansumRaidManager::OnRaiderKilled(AController* Killer)
{
    if (!bRaidActive) return;

    RaidersRemaining--;
    UE_LOG(LogTemp, Log, TEXT("Raider Killed! Remaining: %d"), RaidersRemaining);

    if (RaidersRemaining <= 0)
    {
        EndRaid(true);
    }
}

void ARansumRaidManager::EndRaid(bool bSuccess)
{
    bRaidActive = false;
    ActiveRaidProperty = nullptr;
    
    // Broadcast Notification to all
    FText Msg = bSuccess ? FText::FromString("Raid Defeated! Reward Granted.") : FText::FromString("Raid Failed! Property Destroyed.");
    FLinearColor Color = bSuccess ? FLinearColor::Green : FLinearColor::Red;

    for(FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
    {
        if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Iterator->Get()))
        {
            PC->Client_ShowNotification(Msg, Color);
        }
    }

    if (bSuccess)
    {
        UE_LOG(LogTemp, Log, TEXT("Raid Defeated! Property Safe."));
        
#include "RansumSkillComponent.h"

// ... inside EndRaid ...
        UE_LOG(LogTemp, Log, TEXT("Raid Defeated! Property Safe."));
        
        // Reward Owner
        if (ActiveRaidProperty && !ActiveRaidProperty->OwnerName.IsEmpty())
        {
            // Find PlayerState by Name? Or iterate players.
            // Simplified: If we can find the player, give money.
            // Iterating all players to match name:
            for(FConstPlayerControllerIterator Iterator = GetWorld()->GetPlayerControllerIterator(); Iterator; ++Iterator)
            {
                APlayerController* PC = Iterator->Get();
                if (PC && PC->PlayerState && PC->PlayerState->GetPlayerName() == ActiveRaidProperty->OwnerName)
                {
                    if (ARansumPlayerState* PS = Cast<ARansumPlayerState>(PC->PlayerState))
                    {
                        int32 Reward = 500; // Base Reward
                        PS->AddMoney(Reward);
                        if (PS->SkillComponent)
                        {
                            PS->SkillComponent->AddXP(100);
                        }
                        UE_LOG(LogTemp, Log, TEXT("Granted Reward to %s"), *ActiveRaidProperty->OwnerName);
                    }
                }
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Raid Failed! Property Destroyed."));
        // Penalty?
        if (ActiveRaidProperty)
        {
            ActiveRaidProperty->Health = ActiveRaidProperty->MaxHealth; // Reset for now so it's not permanently dead
            ActiveRaidProperty->CurrentHeat = 0.0f; // Heat reset
        }
    }
    
    bRaidActive = false;
    ActiveRaidProperty = nullptr;
}
