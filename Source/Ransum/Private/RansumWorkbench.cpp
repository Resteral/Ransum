#include "RansumWorkbench.h"
#include "RansumRecipe.h"
#include "RansumCharacter.h"
#include "InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumPlayerState.h"
#include "RansumSkillComponent.h"

ARansumWorkbench::ARansumWorkbench()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;
}

void ARansumWorkbench::BeginPlay()
{
	Super::BeginPlay();
}

FText ARansumWorkbench::GetInteractionPrompt_Implementation()
{
    return FText::FromString("Use Workbench");
}

void ARansumWorkbench::Interact_Implementation(AActor* Interactor)
{
    ARansumCharacter* Player = Cast<ARansumCharacter>(Interactor);
    if (!Player) return;

    // TODO: Open Crafting UI
    // For now: Try to craft the FIRST recipe
    if (AvailableRecipes.Num() > 0)
    {
        Server_CraftItem(Player, AvailableRecipes[0]);
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("No recipes available!"));
    }
}

bool ARansumWorkbench::Server_CraftItem_Validate(ARansumCharacter* Player, URansumRecipe* Recipe) { return true; }
void ARansumWorkbench::Server_CraftItem_Implementation(ARansumCharacter* Player, URansumRecipe* Recipe)
{
    if (!Player || !Recipe || !Player->GetInventoryComponent()) return;

    UInventoryComponent* Inv = Player->GetInventoryComponent();

    // 1. Check Ingredients
    for (const auto& Elem : Recipe->Ingredients)
    {
        URansumItemData* Ingredient = Elem.Key;
        int32 Needed = Elem.Value;
        
        if (!Inv->HasItem(Ingredient, Needed))
        {
            UE_LOG(LogTemp, Warning, TEXT("Missing Ingredient: %s"), *Ingredient->Name.ToString());
            return; // Fail
        }
    }

    // 1.5 Check Skills
    if (ARansumPlayerState* PS = Player->GetPlayerState<ARansumPlayerState>())
    {
        if (PS->SkillComponent)
        {
             for (const auto& SkillElem : Recipe->RequiredSkills)
             {
                 URansumSkillData* Skill = SkillElem.Key;
                 int32 NeededLvl = SkillElem.Value;
                 
                 if (PS->SkillComponent->GetSkillLevel(Skill) < NeededLvl)
                 {
                      UE_LOG(LogTemp, Warning, TEXT("Missing Skill Requirement!"));
                      return; // Fail
                 }
             }
        }
    }

    // 2. Consume Ingredients
    for (const auto& Elem : Recipe->Ingredients)
    {
        Inv->RemoveItem(Elem.Key, Elem.Value);
    }

    // 3. Give Result
    Inv->AddItem(Recipe->ResultItem, Recipe->ResultQuantity);
    
    UE_LOG(LogTemp, Log, TEXT("Crafted: %s"), *Recipe->ResultItem->Name.ToString());
}
