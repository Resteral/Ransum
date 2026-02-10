#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumContainer.h"
#include "Tests/AutomationEditorCommon.h"
#include "Components/PrimitiveComponent.h"
#include "EngineUtils.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumCarryingTest, "Ransum.Gameplay.Carrying", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumCarryingTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Character = World->SpawnActor<ARansumCharacter>();
    ARansumContainer* Container = World->SpawnActor<ARansumContainer>(FVector(100, 0, 0), FRotator::ZeroRotator);

    // Assign Mesh so physics can simulate
    UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh && Container->MeshComp)
    {
        Container->MeshComp->SetStaticMesh(CubeMesh);
    }

    // 2. Test Pickup
    TestFalse("Initially not carrying", Character->bIsCarrying);
    
    // Simulate Server Pickup
    Character->Server_PickupObject_Implementation(Container);

    TestTrue("Is Carrying", Character->bIsCarrying);
    TestEqual("Carried Object is Container", Character->CarriedObject, (AActor*)Container);

    // Verify Attachment
    TestTrue("Attached to Character", Container->GetAttachParentActor() == Character);
    
    // Verify Physics Disabled
    if (UPrimitiveComponent* RootPrim = Cast<UPrimitiveComponent>(Container->GetRootComponent()))
    {
        TestFalse("Physics Disabled", RootPrim->IsSimulatingPhysics());
    }

    // 3. Test Drop
    Character->Server_DropObject_Implementation();

    TestFalse("Not carrying after drop", Character->bIsCarrying);
    TestNull("Carried Object is null", Character->CarriedObject);
    
    // Verify Detachment
    TestTrue("Detached", Container->GetAttachParentActor() == nullptr);

    // Verify Physics Enabled
    if (UPrimitiveComponent* RootPrim = Cast<UPrimitiveComponent>(Container->GetRootComponent()))
    {
        TestTrue("Physics Enabled", RootPrim->IsSimulatingPhysics());
    }

    return true;
}

#endif
