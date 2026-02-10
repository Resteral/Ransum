#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumPlayerState.h"
#include "RansumReputationTypes.h"
#include "Tests/AutomationEditorCommon.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumReputationTest, "Ransum.Economy.Reputation", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumReputationTest::RunTest(const FString& Parameters)
{
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    
    ARansumPlayerState* PS = World->SpawnActor<ARansumPlayerState>();
    TestNotNull("PlayerState Spawned", PS);

    // Initial State Check
    TestEqual("Initial Rep Civilian", PS->GetReputation(ERansumFaction::Civilian), 0);
    TestEqual("Initial Rep Cartel", PS->GetReputation(ERansumFaction::Cartel), 0);
    
    // Modify Rep
    PS->ModifyReputation(ERansumFaction::Cartel, 100);
    TestEqual("Modified Rep Cartel", PS->GetReputation(ERansumFaction::Cartel), 100);
    
    // Modify Negative
    PS->ModifyReputation(ERansumFaction::Cartel, -50);
    TestEqual("Decreased Rep Cartel", PS->GetReputation(ERansumFaction::Cartel), 50);
    
    // Check other faction unaffected
    TestEqual("Civilian Unaffected", PS->GetReputation(ERansumFaction::Civilian), 0);
    
    // Modify new faction
    PS->ModifyReputation(ERansumFaction::Police, 10);
    TestEqual("Police Rep", PS->GetReputation(ERansumFaction::Police), 10);

    return true;
}

#endif
