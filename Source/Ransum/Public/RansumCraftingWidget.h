#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumRecipe.h"
#include "RansumCraftingWidget.generated.h"

/**
 * UI for Crafting Items using Recipes.
 */
UCLASS()
class RANSUM_API URansumCraftingWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "Ransum|Crafting")
    bool CanCraft(URansumRecipe* Recipe);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Crafting")
    void CraftItem(URansumRecipe* Recipe);

    // Filter recipes based on Player's Skill Level?
    UFUNCTION(BlueprintCallable, Category = "Ransum|Crafting")
    TArray<URansumRecipe*> GetAvailableRecipes();

    UPROPERTY(EditDefaultsOnly, Category = "Ransum|Crafting")
    TArray<URansumRecipe*> AllRecipes; // Populated in Editor or Asset Manager
};
