#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumProperty.h"
#include "RansumPlayerState.h"
#include "Tests/AutomationEditorCommon.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumHousingTest, "Ransum.Economy.Housing", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumHousingTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Player = World->SpawnActor<ARansumCharacter>();
    ARansumProperty* Property = World->SpawnActor<ARansumProperty>();
    Property->Price = 500;

    // Setup PlayerState manually since SpawnActor doesn't do full login flow in test
    ARansumPlayerState* PS = World->SpawnActor<ARansumPlayerState>();
    Player->SetPlayerState(PS); 
    PS->SetPlayerName("TestPlayer"); // Need to set name manually for logic check

    // 2. Test Low Money Purchase (Fail)
    PS->SetWantedLevel(0); // Reset
    // PS Money default 0
    Property->TryPurchase(Player);
    
    TestTrue("Property Unowned (Money 0)", Property->OwnerName.IsEmpty());

    // 3. Test Valid Purchase
    PS->AddMoney(1000);
    TestEqual("Money Added", PS->GetMoney(), 1000);
    
    Property->TryPurchase(Player);

    TestEqual("Property Owned", Property->OwnerName, FString("TestPlayer"));
    TestEqual("Money Deducted", PS->GetMoney(), 500);

    return true;
}

#endif
