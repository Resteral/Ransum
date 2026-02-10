#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumItemData.h"
#include "InventoryComponent.h"
#include "Tests/AutomationEditorCommon.h"
#include "Engine/StaticMeshActor.h"
#include "EngineUtils.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumFurnitureTest, "Ransum.Housing.Furniture", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumFurnitureTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Player = World->SpawnActor<ARansumCharacter>();
    
    // Create Floor for trace
    AStaticMeshActor* Floor = World->SpawnActor<AStaticMeshActor>(FVector(100, 0, -100), FRotator::ZeroRotator);
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh && Floor->GetStaticMeshComponent())
    {
        Floor->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
        Floor->SetActorScale3D(FVector(10, 10, 1));
    }

    // 2. Setup Furniture Item
    URansumItemData* BedItem = NewObject<URansumItemData>();
    BedItem->Name = FText::FromString("Bed");
    BedItem->FurnitureActorClass = AActor::StaticClass(); // Simple Actor

    // 3. Add to Inventory
    UInventoryComponent* Inv = Player->GetInventoryComponent();
    if (Inv)
    {
        Inv->AddItem(BedItem, 1);
        TestTrue("Has Item", Inv->HasItem(BedItem, 1));
        
        UE_LOG(LogTemp, Log, TEXT("Test: Calling Server_PlaceFurniture"));

        // 4. Place Furniture
        Player->Server_PlaceFurniture_Implementation(BedItem, FVector(100, 0, 0), FRotator::ZeroRotator);

        // 5. Verify Result
        TestFalse("Item Removed", Inv->HasItem(BedItem, 1));
        
        // Check for spawned actor at location?
        // Hard to find exact actor without ID, but we can search for StaticMeshActor near location
        bool bFound = false;
        for (TActorIterator<AStaticMeshActor> It(World); It; ++It)
        {
            if (It->GetActorLocation().Equals(FVector(100, 0, 0), 10.0f) && *It != Floor)
            {
                bFound = true;
                break;
            }
        }
        TestTrue("Furniture Spawned", bFound);
    }

    return true;
}

#endif
