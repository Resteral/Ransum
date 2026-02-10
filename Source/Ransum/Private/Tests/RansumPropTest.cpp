#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Tests/AutomationEditorCommon.h"
#include "RansumTrap.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "Components/BoxComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumTrapTest, "Ransum.Defense.TrapLogic", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumTrapTest::RunTest(const FString& Parameters)
{
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();

    // Spawn Owner
    ARansumCharacter* OwnerChar = World->SpawnActor<ARansumCharacter>();
    ARansumPlayerState* OwnerPS = World->SpawnActor<ARansumPlayerState>();
    OwnerChar->SetPlayerState(OwnerPS);

    // Spawn Trap
    ARansumTrap* Trap = World->SpawnActor<ARansumTrap>();
    Trap->OwningPlayerState = OwnerPS;
    Trap->TrapDamage = 50.0f;

    // Test 1: Trap ignores Owner
    Trap->OnOverlapBegin(Trap->TriggerComp, OwnerChar, nullptr, 0, false, FHitResult());
    // Can't easily check damage unless we check Health before/after on Owner
    // Assuming Owner Health is 100
    if (OwnerChar->Health < 100.0f)
    {
        AddError("Trap damaged owner!");
    }

    // Spawn Enemy
    ARansumCharacter* Enemy = World->SpawnActor<ARansumCharacter>();
    Enemy->Health = 100.0f;

    // Test 2: Trap damages Enemy
    Trap->OnOverlapBegin(Trap->TriggerComp, Enemy, nullptr, 0, false, FHitResult());
    if (Enemy->Health >= 100.0f)
    {
        AddError("Trap failed to damage enemy!");
    }

    return true;
}
