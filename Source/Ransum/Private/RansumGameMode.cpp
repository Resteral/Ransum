// Copyright Epic Games, Inc. All Rights Reserved.

#include "RansumGameMode.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "RansumPlayerController.h"
#include "RansumQuestComponent.h"
#include "RansumTurret.h"
#include "RansumTrap.h"
#include "RansumLootContainer.h"
#include "RansumProperty.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"
#include "InventoryComponent.h"
#include "RansumSaveGame.h"
#include "RansumProperty.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerState.h"
#include "RansumSkillComponent.h"
#include "RansumQuestComponent.h"
#include "RansumSkillData.h"
#include "RansumQuestData.h"

ARansumGameMode::ARansumGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

    // Use our custom PlayerState
    PlayerStateClass = ARansumPlayerState::StaticClass();
    PlayerControllerClass = ARansumPlayerController::StaticClass();
}

#include "RansumRaidManager.h"

void ARansumGameMode::StartPlay()
{
	Super::StartPlay();
    
    // Create Raid Manager
    if (!RaidManager)
    {
        RaidManager = GetWorld()->SpawnActor<ARansumRaidManager>();
    }

    // Load World State
    LoadGame();
}

void ARansumGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);
    
    if (CurrentSaveGame)
    {
        if (ARansumPlayerState* PS = NewPlayer->GetPlayerState<ARansumPlayerState>())
        {
             // Restore Progress
             PS->LoadProgress(CurrentSaveGame);

             // Restore Property Ownership Links
             FString PName = PS->GetPlayerName();
             for (TActorIterator<ARansumProperty> It(GetWorld()); It; ++It)
             {
                 ARansumProperty* Prop = *It;
                 if (Prop && Prop->OwnerName == PName)
                 {
                     PS->RegisterProperty(Prop);
                 }
             }
        }
    }
}

void ARansumGameMode::Logout(AController* Exiting)
{
    SavePlayerData(Exiting);
    Super::Logout(Exiting);
}

void ARansumGameMode::SaveGame()
{
    if (!CurrentSaveGame) CurrentSaveGame = Cast<URansumSaveGame>(UGameplayStatics::CreateSaveGameObject(URansumSaveGame::StaticClass()));

    // 1. Save all Players (if online)
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(It->Get()))
        {
            if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
            {
                PS->SaveProgress(CurrentSaveGame);
            }
        }
    }

    UGameplayStatics::SaveGameToSlot(CurrentSaveGame, "RansumSaveSlot", 0);
    UE_LOG(LogTemp, Log, TEXT("Game Saved!"));
}

void ARansumGameMode::SaveWorldState(URansumSaveGame* SaveInst)
{
    if (!SaveInst) return;

    SaveInst->PlacedFurniture.Empty();
    SaveInst->SavedProperties.Empty();

    // Iterate Turrets
    for (TActorIterator<ARansumTurret> It(GetWorld()); It; ++It)
    {
        ARansumTurret* Actor = *It;
        if (IsValid(Actor))
        {
             FFurnitureSaveData Data;
             Data.ClassToSpawn = Actor->GetClass();
             Data.Transform = Actor->GetActorTransform();
             Data.Health = Actor->Health;
             Data.OwnerPlayerName = Actor->OwnerPlayerName;
             SaveInst->PlacedFurniture.Add(Data);
        }
    }

    // Iterate Traps
    for (TActorIterator<ARansumTrap> It(GetWorld()); It; ++It)
    {
        ARansumTrap* Actor = *It;
        if (IsValid(Actor))
        {
             FFurnitureSaveData Data;
             Data.ClassToSpawn = Actor->GetClass();
             Data.Transform = Actor->GetActorTransform();
             Data.Health = Actor->Health; 
             Data.OwnerPlayerName = Actor->OwnerPlayerName;
             SaveInst->PlacedFurniture.Add(Data);
        }
    }

    // Iterate Properties (Level Actors)
    for (TActorIterator<ARansumProperty> It(GetWorld()); It; ++It)
    {
        ARansumProperty* Prop = *It;
        if (Prop)
        {
            FPropertySaveData Data;
            Data.PropertyName = Prop->GetName();
            Data.Location = Prop->GetActorLocation(); 
            Data.OwnerName = Prop->OwnerName;
            Data.Health = Prop->Health;
            Data.Heat = Prop->CurrentHeat;
            SaveInst->SavedProperties.Add(Data);
        }
    }
}

void ARansumGameMode::LoadGame()
{
    if (UGameplayStatics::DoesSaveGameExist("RansumSaveSlot", 0))
    {
        CurrentSaveGame = Cast<URansumSaveGame>(UGameplayStatics::LoadGameFromSlot("RansumSaveSlot", 0));
        UE_LOG(LogTemp, Log, TEXT("Game Loaded!"));
        
        if (CurrentSaveGame)
        {
             LoadWorldState(CurrentSaveGame);
        }
    }
    else
    {
        CurrentSaveGame = Cast<URansumSaveGame>(UGameplayStatics::CreateSaveGameObject(URansumSaveGame::StaticClass()));
        UE_LOG(LogTemp, Log, TEXT("Created New SaveGame"));
    }
}

void ARansumGameMode::LoadWorldState(URansumSaveGame* SaveInst)
{
    if (!SaveInst) return;

    // Restore Furniture logic (Spawn loop)
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    for (const FFurnitureSaveData& Data : SaveInst->PlacedFurniture)
    {
        if (!Data.ClassToSpawn) continue;

        AActor* SpawnedInfo = GetWorld()->SpawnActor<AActor>(Data.ClassToSpawn, Data.Transform, SpawnParams);
        if (SpawnedInfo)
        {
            if (ARansumTurret* Turret = Cast<ARansumTurret>(SpawnedInfo)) 
            {
                 Turret->Health = Data.Health;
                 Turret->OwnerPlayerName = Data.OwnerPlayerName;
            }
            else if (ARansumTrap* Trap = Cast<ARansumTrap>(SpawnedInfo)) 
            {
                 Trap->Health = Data.Health;
                 Trap->OwnerPlayerName = Data.OwnerPlayerName;
            }
        }
    }

    // Restore Properties
    for (const FPropertySaveData& Data : SaveInst->SavedProperties)
    {
        for (TActorIterator<ARansumProperty> It(GetWorld()); It; ++It)
        {
            ARansumProperty* Prop = *It;
            // Check if match
            // Distance check is robust enough for level actors that don't move
            if (FVector::Dist(Prop->GetActorLocation(), Data.Location) < 10.0f)
            {
                Prop->OwnerName = Data.OwnerName;
                Prop->Health = Data.Health;
                Prop->CurrentHeat = Data.Heat;
                Prop->ForceNetUpdate(); // Ensure clients see new owner
                break;
            }
        }
    }
}

void ARansumGameMode::SavePlayerData(AController* PC)
{
    if (!PC) return;
    
    // Ensure we have a valid save game instance
    if (!CurrentSaveGame)
    {
        LoadGame(); // Will load or create
    }

    if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
    {
        PS->SaveProgress(CurrentSaveGame);
        SaveGame(); // Commit to disk
    }
}

FString ARansumGameMode::ValidatePlayerID(AController* PC)
{
    // In real env, use UniqueId. For testing/PIE, use PlayerName or "Player1".
    if (PC && PC->PlayerState)
    {
        return PC->PlayerState->GetPlayerName();
    }
    return "Unknown";
}

void ARansumGameMode::LoadCharacterInventory(ARansumCharacter* Char)
{
    if (!Char || !CurrentSaveGame) return;

    ARansumPlayerState* PS = Char->GetPlayerState<ARansumPlayerState>();
    if (!PS) return;

    // LoadProgress will handle Inventory loading since Char is now the Pawn
    PS->LoadProgress(CurrentSaveGame);
}

void ARansumGameMode::OnPlayerKilled(AController* Victim, AController* Killer, AActor* DamageCauser)
{
    // Handle Death Logic
    if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Victim))
    {
        PC->ShowDeathScreen();
    }
    
    // Raid Logic: Check if victim was a raider (AI)
    if (RaidManager && Victim && !Victim->IsPlayerController())
    {
        RaidManager->OnRaiderKilled(Killer);

        // Spawn Loot Bag
        if (APawn* VictimPawn = Victim->GetPawn())
        {
             // Check if it has inventory
             if (UInventoryComponent* VicInv = VictimPawn->FindComponentByClass<UInventoryComponent>())
             {
                 if (VicInv->Items.Num() > 0)
                 {
                     FActorSpawnParameters SpawnParams;
                     SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
                     
                     ARansumLootContainer* Bag = GetWorld()->SpawnActor<ARansumLootContainer>(ARansumLootContainer::StaticClass(), VictimPawn->GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
                     if (Bag && Bag->InventoryComponent)
                     {
                         // Transfer Items
                         for (const FInventoryItem& Item : VicInv->Items)
                         {
                             Bag->InventoryComponent->AddItem(Item.ItemData, Item.Quantity);
                         }
                         // Clear Victim inventory so it doesn't double drop if destroyed later?
                         VicInv->Items.Empty(); 
                     }
                 }
             }
        }
    }

    // Quest Logic: Track Kills
    if (Killer)
    {
        if (ARansumPlayerState* KillerPS = Killer->GetPlayerState<ARansumPlayerState>())
        {
            if (KillerPS->QuestComponent)
            {
                // Identify Victim "ID" for Quest
                // Ideally, characters have an ID or Tag. 
                // For now, let's use the Actor Class Name or a Tag?
                // Or check if it implements an Interface with GetID?
                
                FName TargetID = NAME_None;
                if (APawn* VictimPawn = Victim->GetPawn())
                {
                     // Simple ID: Class Name
                     TargetID = *VictimPawn->GetClass()->GetName();
                     
                     // Or "Cop" if it's a cop
                     // if (VictimPawn->IsA(ARansumCop::StaticClass())) TargetID = "Cop";
                }
                
                // Let's pass the raw class name for now, data assets will match it.
                // NOTE: Class names often include "BP_" prefix and "_C" suffix in UE.
                // Better to simple tag check if possible.
                
                if (TargetID != NAME_None)
                {
                    KillerPS->QuestComponent->OnObjectiveUpdate(EObjectiveType::Kill, TargetID, 1);
                }
                
                // Always try "Enemy" generic?
                KillerPS->QuestComponent->OnObjectiveUpdate(EObjectiveType::Kill, FName("Enemy"), 1);
            }
        }
    }
}

void ARansumGameMode::RequestRespawn(AController* Controller)
{
    if (Controller)
    {
        if (APawn* P = Controller->GetPawn())
        {
            P->Destroy();
        }

        RestartPlayer(Controller);
    }
}
