#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumSkillData.generated.h"

UENUM(BlueprintType)
enum class ERansumStatType : uint8
{
    None,
    MaxHealth,
    MovementSpeed,
    SellPrice_Multiplier,
    BuyPrice_Discount,
    CraftingSpeed,
    CarryCapacity
};

/**
 * Data Asset defining a specific Skill in the tree.
 */
UCLASS()
class RANSUM_API URansumSkillData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FText SkillName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FText Description;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    UTexture2D* Icon;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    int32 MaxLevel = 1;

    // Prerequisite skill needed to unlock this one
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    URansumSkillData* ParentSkill;

    // Stat Modifiers applied when unlocked (e.g. Speed 1.1f)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    TMap<ERansumStatType, float> Modifiers;
};
