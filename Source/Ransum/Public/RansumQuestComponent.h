#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RansumQuestData.h"
#include "RansumSaveGame.h"
#include "InventoryTypes.h"
#include "RansumQuestComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, URansumQuestData*, Quest);

USTRUCT(BlueprintType)
struct FActiveQuest
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    URansumQuestData* Data = nullptr;

    UPROPERTY(BlueprintReadOnly)
    TArray<int32> ObjectiveProgress; // Matches Index of Data->Objectives

    bool IsComplete() const;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RANSUM_API URansumQuestComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	URansumQuestComponent();

protected:
	virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:	
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Quests")
    TArray<FActiveQuest> ActiveQuests;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Quests")
    TArray<URansumQuestData*> CompletedQuests;

    UFUNCTION(BlueprintCallable, Category = "Quests")
    void AcceptQuest(URansumQuestData* Quest);

    UFUNCTION(BlueprintCallable, Category = "Quests")
    void OnObjectiveUpdate(EObjectiveType Type, FName TargetID, int32 Amount);

    UFUNCTION()
    void OnItemAdded(URansumItemData* Item, int32 Quantity);

    // --- Persistence ---
    UFUNCTION(BlueprintCallable, Category = "Persistence")
    FQuestSaveData GetSaveData() const;

    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void LoadSaveData(const FQuestSaveData& Data);

    UPROPERTY(BlueprintAssignable)
    FOnQuestCompleted OnQuestCompleted;

private:
    void CompleteQuest(int32 Index);
};
