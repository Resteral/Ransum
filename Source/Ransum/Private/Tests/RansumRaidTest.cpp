#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumRaidManager.h"
#include "RansumProperty.h"
#include "RansumGameMode.h"
#include "Kismet/GameplayStatics.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumRaidTest, "Ransum.Raid.Basic", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumRaidTest::RunTest(const FString& Parameters)
{
    // Setup World
    UWorld* World = UWorld::CreateWorld(EWorldType::Game, false);
    if (!World) return false;

    // Create GameMode (needed for RaidManager)
    ARansumGameMode* GM = World->SpawnActor<ARansumGameMode>();
    // World->SetAuthGameMode(GM); // Invalid in 5.x, removed.
    
    // Manually init RaidManager since StartPlay might not run in simple test env unless we assume it
    if (!GM->RaidManager)
    {
        GM->RaidManager = World->SpawnActor<ARansumRaidManager>();
    }

    // Spawn Property
    ARansumProperty* Prop = World->SpawnActor<ARansumProperty>();
    Prop->OwnerName = "TestPlayer"; // Must be owned
    Prop->MaxHeat = 100.0f;
    Prop->CurrentHeat = 0.0f;

    // Test Heat Accumulation
    Prop->AddHeat(50.0f);
    TestEqual("Current Heat Half", Prop->CurrentHeat, 50.0f);

    // Test Trigger
    // Note: StartRaid spawns actors, might require NavSystem or fallback. 
    // RaidManager fallback logic handles no-navmesh.
    
    Prop->AddHeat(60.0f); // Over 100
    
    // Manually trigger raid as TriggerRaid relies on GetAuthGameMode() which isn't valid here
    GM->RaidManager->StartRaid(Prop, 1);
    TestTrue("Raid Active in Manager", GM->RaidManager->bRaidActive);
    TestEqual("Active Property is Set", GM->RaidManager->ActiveRaidProperty, Prop);
    TestEqual("Heat Reset", Prop->CurrentHeat, 0.0f);

    // Test End Raid via Kill
    // Simulating kills
    int32 Raiders = GM->RaidManager->TotalRaiders;
    for (int i = 0; i < Raiders; i++)
    {
        GM->RaidManager->OnRaiderKilled(nullptr);
    }
    
    TestFalse("Raid ended after all killed", GM->RaidManager->bRaidActive);

    World->DestroyWorld(false);
    return true;
}
#endif
