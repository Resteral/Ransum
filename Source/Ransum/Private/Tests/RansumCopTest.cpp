#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Perception/AIPerceptionTypes.h"
#include "RansumCharacter.h"
#include "RansumCharacter.h"
#include "InventoryComponent.h"
#include "RansumCop.h"
#include "RansumItemData.h"
#include "RansumPlayerState.h"
#include "Tests/AutomationEditorCommon.h"
#include "Engine/StaticMeshActor.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumCopTest, "Ransum.Gameplay.Cop", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumCopTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Player = World->SpawnActor<ARansumCharacter>(FVector(0,0,0), FRotator::ZeroRotator);
    ARansumCop* Cop = World->SpawnActor<ARansumCop>(FVector(500,0,0), FRotator::ZeroRotator);

    // 2. Setup Player Carrying and Inventory
    AActor* DummyItem = World->SpawnActor<AStaticMeshActor>(FVector(0,0,0), FRotator::ZeroRotator);
    Player->PickupObject(DummyItem);

    // Setup Inventory
    UInventoryComponent* Inv = Player->GetInventoryComponent();
    URansumItemData* Drugs = NewObject<URansumItemData>();
    URansumItemData* Water = NewObject<URansumItemData>();

    if (Inv)
    {
        // Add Illegal Item
        Drugs->Name = FText::FromString("Drugs");
        Drugs->bIsIllegal = true;
        Inv->AddItem(Drugs, 5);

        // Add Legal Item
        Water->Name = FText::FromString("Water");
        Water->bIsIllegal = false;
        Inv->AddItem(Water, 2);

        // Verify Initial State
        TestTrue("Has Drugs", Inv->HasItem(Drugs, 5));
        TestTrue("Has Water", Inv->HasItem(Water, 2));
    }

    // 3. Test Detection Logic (Wanted Level)
    ARansumPlayerState* PS = Player->GetPlayerState<ARansumPlayerState>();
    if (PS)
    {
        PS->SetWantedLevel(5); // Make them wanted
    }
    
    // Call OnTargetPerceived
    // FAIStimulus Stim; // Protected member issue
    // Stim.bSuccessfullySensed = true;
    // Cop->OnTargetPerceived(Player, Stim);

    // 4. Test Arrest Logic
    // Move player into range
    Player->SetActorLocation(Cop->GetActorLocation() + FVector(50, 0, 0));
    
    // Call Arrest
    Cop->TryArrest(Player);

    // 5. Verify Consequences
    TestFalse("Player dropped item", Player->bIsCarrying);
    
    // Verify Wanted Level cleared
    if (PS)
    {
        TestEqual("Wanted Level Cleared", PS->WantedLevel, 0);
    }
    
    // Verify Confiscation
    if (Inv)
    {
        // Need to retrieve the references again if they were new objects? 
        // No, local pointers still valid, but we need to check if they exist in inventory
        // Note: NewObject created them, they are distinct
        // We need to find items by matching pointer or name?
        // HasItem checks pointer logic
        
        // Drugs should be gone checks Quantity? HasItem returns true if count >= Quantity
        // So HasItem(Drugs, 1) should be False
        TestFalse("Drugs Confiscated", Inv->HasItem(FindObject<URansumItemData>(0, *Drugs->GetPathName()), 1));
        
        // Water should remain
        TestTrue("Water Kept", Inv->HasItem(FindObject<URansumItemData>(0, *Water->GetPathName()), 2));
    }
    
    // Verify Jail Teleport
    TestEqual("Player Jailed Location Z", Player->GetActorLocation().Z, 500.0);

    return true;
}

#endif
