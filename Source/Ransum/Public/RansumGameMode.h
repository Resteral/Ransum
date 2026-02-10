// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RansumGameMode.generated.h"

UCLASS(minimalapi)
class ARansumGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARansumGameMode();

    virtual void StartPlay() override;
    virtual void Logout(AController* Exiting) override;
    // --- Persistence ---
    UPROPERTY()
    class URansumSaveGame* CurrentSaveGame;
    virtual void PostLogin(APlayerController* NewPlayer) override;

    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void SaveGame();

    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void LoadGame();

    void SaveWorldState(URansumSaveGame* SaveInst);
    void LoadWorldState(URansumSaveGame* SaveInst);

    // --- Death & Respawn ---
    virtual void OnPlayerKilled(AController* Victim, AController* Killer, AActor* DamageCauser);

    UFUNCTION(BlueprintCallable, Category = "GameMode")
    void RequestRespawn(AController* Controller);
    // -----------------------

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    class ARansumRaidManager* RaidManager;

public:
    void LoadCharacterInventory(class ARansumCharacter* Char);
    void SavePlayerData(AController* PC);

protected:

    FString ValidatePlayerID(AController* PC);
    
    // Timer to auto-save?
};
