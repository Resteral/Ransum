#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumItemData.h"
#include "RansumSkillData.h"
#include "RansumRecipe.generated.h"

UCLASS(BlueprintType)
class RANSUM_API URansumRecipe : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    FText RecipeName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    URansumItemData* ResultItem;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    int32 ResultQuantity = 1;

    // Map of Ingredient Item -> Quantity Required
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    TMap<URansumItemData*, int32> Ingredients;

    // Skill Requirements (Skill Data -> Min Level)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    TMap<URansumSkillData*, int32> RequiredSkills;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting")
    float CraftingTime = 2.0f;
};
