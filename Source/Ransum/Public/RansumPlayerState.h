#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "RansumReputationTypes.h"
#include "RansumSaveGame.h"
#include "RansumPlayerState.generated.h"

/**
 * Ransum Player State - Holds persistent player data (Money, Faction, etc.)
 */
UCLASS()
class RANSUM_API ARansumPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
    ARansumPlayerState();

protected:
    virtual void BeginPlay() override;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:
    // TODO: Add Reputation, Faction properties here later

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Ransum|Economy")
    int32 Money = 0;

    UFUNCTION(BlueprintCallable, Category = "Ransum|Economy")
    void AddMoney(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Economy")
    bool RemoveMoney(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Economy")
    int32 GetMoney() const;

    // --- Reputation System ---
    // TMap replication is not supported directly. Using Array indexed by Enum.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Ransum|Reputation")
    TArray<int32> ReputationValues;

    UFUNCTION(BlueprintCallable, Category = "Ransum|Reputation")
    void ModifyReputation(ERansumFaction Faction, int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Reputation")
    int32 GetReputation(ERansumFaction Faction) const;
    // -------------------------

    // --- Crime System ---
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Ransum|Crime")
    int32 WantedLevel = 0;

    UFUNCTION(BlueprintCallable, Category = "Ransum|Crime")
    void SetWantedLevel(int32 NewLevel);
    // --------------------

    // --- Progression ---
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ransum|Components")
    class URansumSkillComponent* SkillComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ransum|Components")
    class URansumQuestComponent* QuestComponent;

    // --- Persistence ---
    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void SaveProgress(class URansumSaveGame* SaveObject);

    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void LoadProgress(class URansumSaveGame* SaveObject);

    // --- Property Management ---
    // List of properties owned by this player. Needed for UI alerts (Raid Warnings).
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Category = "Ransum|Properties")
    TArray<class ARansumProperty*> OwnedProperties;

    UFUNCTION(BlueprintCallable, Category = "Ransum|Properties")
    void RegisterProperty(class ARansumProperty* NewProperty);
};
