#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumBobber.h"
#include "Tests/AutomationEditorCommon.h"
#include "Engine/World.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumFishingTest, "Ransum.Gameplay.Fishing", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumFishingTest::RunTest(const FString& Parameters)
{
    // 1. Setup World & Character
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Char = World->SpawnActor<ARansumCharacter>();
    
    // 2. Start Fishing
    // Simulate Server call since we are in test env (HasAuthority = true usually)
    Char->Server_StartFishing_Implementation();
    
    // 3. Verify Bobber Spawned
    ARansumBobber* Bobber = Char->CurrentBobber;
    TestNotNull("Bobber Spawned", Bobber);
    
    if (Bobber)
    {
        TestEqual("Bobber Owner", Bobber->OwningFisher, Char);
        
        // 4. Stop Fishing
        Char->Server_StopFishing_Implementation();
        
        // 5. Verify Bobber Destroyed
        // CurrentBobber ptr should be null
        TestNull("Bobber Reference Cleared", Char->CurrentBobber);
        TestTrue("Bobber Destroyed", Bobber->IsPendingKillPending());
    }

    return true;
}

#endif
