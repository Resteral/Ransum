#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumQuestData.generated.h"

UENUM(BlueprintType)
enum class EObjectiveType : uint8
{
    Collect,
    Kill,
    Visit,
    Craft
};

USTRUCT(BlueprintType)
struct FQuestObjective
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    EObjectiveType Type = EObjectiveType::Collect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    FName TargetID; // ItemName, NPCName, or LocationName

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    int32 CountRequired = 1;
};

/**
 * Data Asset defining a Quest.
 */
UCLASS()
class RANSUM_API URansumQuestData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Quest")
    FText QuestName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Quest")
    FText Description;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Quest")
    TArray<FQuestObjective> Objectives;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Quest")
    int32 RewardXP = 100;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Quest")
    int32 RewardMoney = 50;
};
