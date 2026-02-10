#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Tests/AutomationEditorCommon.h"
#include "RansumTurret.h"
#include "RansumCop.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "Perception/PawnSensingComponent.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumDefenseTest, "Ransum.Defense.TurretLogic", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumDefenseTest::RunTest(const FString& Parameters)
{
    // Create World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    
    // Spawn Owner
    ARansumCharacter* OwnerChar = World->SpawnActor<ARansumCharacter>();
    ARansumPlayerState* OwnerPS = World->SpawnActor<ARansumPlayerState>();
    OwnerChar->SetPlayerState(OwnerPS); // Fake possession

    // Spawn Turret
    ARansumTurret* Turret = World->SpawnActor<ARansumTurret>();
    Turret->OwningPlayerState = OwnerPS;
    Turret->Damage = 50.0f;


    // Test 1: Turret Should Ignore Owner
    Turret->OnSeePawn(OwnerChar);
    if (Turret->CurrentTarget != nullptr)
    {
        AddError("Turret targeted its owner!");
    }
    
    // Spawn Enemy
    ARansumCop* Raider = World->SpawnActor<ARansumCop>();
    Raider->Health = 100.0f;

    // Test 2: Turret Should Target Raider
    Turret->OnSeePawn(Raider);
    if (Turret->CurrentTarget != Raider)
    {
        AddError("Turret failed to target Raider!");
    }
    else
    {
        // Simulate Fire
        Turret->Fire();
        if (Raider->Health >= 100.0f)
        {
            AddError("Turret Fire did not damage Raider (or hit failed in empty world)");
            // Note: LineTrace might fail if they are at exact same location or no physics.
            // Adjust positions
            Turret->SetActorLocation(FVector(0,0,0));
            Raider->SetActorLocation(FVector(500,0,0));
            Turret->Fire();
            // We rely on standard LineTrace, might need collision enabled in test world.
        }
    }

    return true;
}
