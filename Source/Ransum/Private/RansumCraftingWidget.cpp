#include "RansumCraftingWidget.h"
#include "RansumPlayerController.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"
#include "RansumSkillComponent.h"

bool URansumCraftingWidget::CanCraft(URansumRecipe* Recipe)
{
    if (!Recipe) return false;

    APlayerController* PC = GetOwningPlayer();
    if (!PC) return false;

    APawn* Pawn = PC->GetPawn();
    if (!Pawn) return false;

    UInventoryComponent* Inv = Pawn->FindComponentByClass<UInventoryComponent>();
    if (!Inv) return false;

    // Check Requirements
    for (auto& Elem : Recipe->Ingredients)
    {
        URansumItemData* RequiredItem = Elem.Key;
        int32 RequiredQty = Elem.Value;

        if (Inv->GetItemQuantity(RequiredItem) < RequiredQty)
        {
            return false;
        }
    }

    // Check Skills
    if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
    {
        if (PS->SkillComponent)
        {
             for (auto& SkillElem : Recipe->RequiredSkills)
             {
                 if (PS->SkillComponent->GetSkillLevel(SkillElem.Key) < SkillElem.Value)
                 {
                     return false;
                 }
             }
        }
    }

    return true;
}

void URansumCraftingWidget::CraftItem(URansumRecipe* Recipe)
{
    if (!CanCraft(Recipe)) return;

    APawn* Pawn = GetOwningPlayerPawn();
    if (!Pawn) return;

    UInventoryComponent* Inv = Pawn->FindComponentByClass<UInventoryComponent>();
    if (Inv)
    {
        // Consume Ingredients
        for (auto& Elem : Recipe->Ingredients)
        {
            Inv->RemoveItem(Elem.Key, Elem.Value);
        }

        // Grant Result
        Inv->AddItem(Recipe->ResultItem, Recipe->ResultQuantity);
        
        // Notify/Sound?
    }
}

TArray<URansumRecipe*> URansumCraftingWidget::GetAvailableRecipes()
{
    // Filter logic if needed (e.g. only show what you have skills for)
    // For now return all
    return AllRecipes;
}
