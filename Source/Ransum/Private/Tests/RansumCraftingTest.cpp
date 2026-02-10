#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumItemData.h"
#include "InventoryComponent.h"
#include "RansumRecipe.h"
#include "RansumWorkbench.h"
#include "Tests/AutomationEditorCommon.h"
#include "Engine/StaticMeshActor.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumCraftingTest, "Ransum.Production.Crafting", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumCraftingTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Player = World->SpawnActor<ARansumCharacter>();
    ARansumWorkbench* Bench = World->SpawnActor<ARansumWorkbench>();

    // 2. Setup Items
    URansumItemData* Metal = NewObject<URansumItemData>();
    Metal->Name = FText::FromString("Metal Scrap");

    URansumItemData* Lockpick = NewObject<URansumItemData>();
    Lockpick->Name = FText::FromString("Lockpick");

    URansumItemData* Wood = NewObject<URansumItemData>();
    Wood->Name = FText::FromString("Wood");

    URansumItemData* Bed = NewObject<URansumItemData>();
    Bed->Name = FText::FromString("Bed");
    Bed->FurnitureActorClass = AActor::StaticClass(); // Valid furniture

    // 3. Setup Recipe 1 (Metal -> Lockpick)
    URansumRecipe* LockpickRecipe = NewObject<URansumRecipe>();
    LockpickRecipe->RecipeName = FText::FromString("Craft Lockpick");
    LockpickRecipe->ResultItem = Lockpick;
    LockpickRecipe->ResultQuantity = 1;
    LockpickRecipe->Ingredients.Add(Metal, 1);

    // 4. Setup Recipe 2 (Wood -> Bed)
    URansumRecipe* BedRecipe = NewObject<URansumRecipe>();
    BedRecipe->RecipeName = FText::FromString("Craft Bed");
    BedRecipe->ResultItem = Bed;
    BedRecipe->ResultQuantity = 1;
    BedRecipe->Ingredients.Add(Wood, 5);

    // 5. Test Case 1: Craft Lockpick
    // Give Ingredients
    UInventoryComponent* Inv = Player->GetInventoryComponent();
    if (Inv)
    {
        Inv->AddItem(Metal, 1);
        TestTrue("Has Metal", Inv->HasItem(Metal, 1));
        
        // Setup Bench
        Bench->AvailableRecipes.Empty();
        Bench->AvailableRecipes.Add(LockpickRecipe);
        
        // Interact
        Bench->Interact(Player);
        
        // Verify
        TestFalse("Metal Consumed", Inv->HasItem(Metal, 1));
        TestTrue("Lockpick Crafted", Inv->HasItem(Lockpick, 1));
    }

    // 6. Test Case 2: Craft Furniture
    if (Inv)
    {
        Inv->AddItem(Wood, 5);
        
        // Setup Bench
        Bench->AvailableRecipes.Empty();
        Bench->AvailableRecipes.Add(BedRecipe);
        
        // Interact
        Bench->Interact(Player);
        
        // Verify
        TestFalse("Wood Consumed", Inv->HasItem(Wood, 5));
        TestTrue("Bed Crafted", Inv->HasItem(Bed, 1));
        
        // Optional: Verify bed can be placed? (Covered in FurnitureTest)
    }

    return true;
}

#endif
