#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "Engine/DamageEvents.h"
#include "Tests/AutomationEditorCommon.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumCombatTest, "Ransum.Combat.Damage", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumCombatTest::RunTest(const FString& Parameters)
{
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    
    ARansumCharacter* Character = World->SpawnActor<ARansumCharacter>();
    TestNotNull("Character Spawned", Character);

    // Initial Health
    TestEqual("Initial Health", Character->Health, 100.0f);

    // Take Damage
    float Damage = 20.0f;
    Character->TakeDamage(Damage, FDamageEvent(), nullptr, nullptr);
    TestEqual("Health after damage", Character->Health, 80.0f);

    // Take Fatal Damage
    Character->TakeDamage(100.0f, FDamageEvent(), nullptr, nullptr);
    TestEqual("Health check", Character->Health, -20.0f); // Should be <= 0

    // Test Timer Logic (Basic check if function binds)
    // Character->StartRedLight();
    // TestTrue("Fire Timer Active", World->GetTimerManager().IsTimerActive(Character->FireTimerHandle));
    // Character->StopRedLight();
    // TestFalse("Fire Timer Cleared", World->GetTimerManager().IsTimerActive(Character->FireTimerHandle));

    return true;
}
#endif
