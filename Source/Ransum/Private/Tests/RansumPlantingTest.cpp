#if WITH_EDITOR
#include "RansumCharacter.h"
#include "RansumPlant.h"
#include "InventoryComponent.h"
#include "RansumItemData.h"
#include "Tests/AutomationEditorCommon.h"
#include "EngineUtils.h"
#include "Components/BoxComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumPlantingTest, "Ransum.Gameplay.Planting", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumPlantingTest::RunTest(const FString& Parameters)
{
    // 1. Setup World and Character
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Character = World->SpawnActor<ARansumCharacter>();

    // Spawn Floor for planting
    AActor* FloorActor = World->SpawnActor<AActor>(FVector(0, 0, -50), FRotator::ZeroRotator);
    UBoxComponent* Box = NewObject<UBoxComponent>(FloorActor);
    Box->SetBoxExtent(FVector(1000, 1000, 10));
    Box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Box->SetCollisionResponseToAllChannels(ECR_Block);
    Box->RegisterComponent();
    FloorActor->SetRootComponent(Box);

    // 2. Create Dummy Assets
    URansumItemData* SeedItem = NewObject<URansumItemData>();
    SeedItem->Name = FText::FromString("Test Seed");
    
    URansumItemData* ProductItem = NewObject<URansumItemData>();
    ProductItem->Name = FText::FromString("Test Bud");

    // 3. Configure Character
    Character->SeedItemData = SeedItem;
    // We can't easily set TSubclassOf dynamically without a real blueprint or class lookup, 
    // so we will test the logic by manually spawning the plant and testing ITs logic, 
    // and separately testing the Character's inventory logic.

    // OR we use the StaticClass of the C++ class
    Character->PlantClass = ARansumPlant::StaticClass();

    // 4. Test Planting Logic (Has Seed)
    UInventoryComponent* InvComp = Character->FindComponentByClass<UInventoryComponent>();
    if (!InvComp) return false;

    InvComp->AddItem(SeedItem, 1);
    TestTrue("Has Seed", InvComp->HasItem(SeedItem, 1));
    
    // Call Plant (Simulate Server RPC)
    Character->Server_TryPlantSeed_Implementation();

    // Verify Seed Removed
    TestFalse("Seed Removed", InvComp->HasItem(SeedItem, 1));

    // Verify Plant Spawned (Find Actor)
    // There should be 1 plant now
    int32 PlantCount = 0;
    for (TActorIterator<ARansumPlant> It(World); It; ++It)
    {
        PlantCount++;
        // Test Growth Logic
        ARansumPlant* Plant = *It;
        Plant->HarvestItem = ProductItem;
        
        TestEqual("Stage is Seed", Plant->CurrentStage, EPlantStage::Seed);
        
        // Force Grow
        Plant->AdvanceStage(); // Veg
        TestEqual("Stage is Veg", Plant->CurrentStage, EPlantStage::Vegetative);
        Plant->AdvanceStage(); // Flower
        TestEqual("Stage is Flower", Plant->CurrentStage, EPlantStage::Flowering);
        Plant->AdvanceStage(); // Harvest
        TestEqual("Stage is Harvest", Plant->CurrentStage, EPlantStage::Harvestable);

        // Test Harvest Logic
        Plant->Interact_Implementation(Character);
    }

    TestTrue("Plant Spawned", PlantCount > 0);
    
    // Verify Product Added
    TestTrue("Got Product", InvComp->HasItem(ProductItem, 1));

    return true;
}

#endif
