#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "RansumCharacter.h"
#include "RansumItemData.h"
#include "Tests/AutomationEditorCommon.h"
#include "Engine/StaticMeshActor.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumEquipmentTest, "Ransum.Gameplay.Equipment", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumEquipmentTest::RunTest(const FString& Parameters)
{
    // 1. Setup World
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();
    ARansumCharacter* Character = World->SpawnActor<ARansumCharacter>();

    // 2. Create Dummy Item Data
    URansumItemData* BackItem = NewObject<URansumItemData>();
    BackItem->Name = FText::FromString("Test Backpack");
    BackItem->EquipmentSlot = EEquipmentSlot::Back;
    // Load a mesh so we spawn a StaticMeshActor
    BackItem->EquippedMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));

    // 3. Test Equip
    Character->EquipItem(BackItem);

    // Verify Is in Array
    TestEqual("EquippedActors count", Character->EquippedActors.Num(), 1);

    if (Character->EquippedActors.Num() > 0)
    {
        AActor* EquippedActor = Character->EquippedActors[0];
        TestNotNull("Equipped Actor Exists", EquippedActor);

        // Verify Tag
        FString ExpectedTag = FString::Printf(TEXT("Slot_%d"), (int32)EEquipmentSlot::Back);
        TestTrue("Has Slot Tag", EquippedActor->ActorHasTag(FName(*ExpectedTag)));

        // Verify Attachment
        TestEqual("Attached to Character", EquippedActor->GetAttachParentActor(), (AActor*)Character);

        // Verify Socket (Should be Spine_Socket or fallback)
        // Since test char has no mesh, it falls back to Root, but function attempts socket first.
        // We just check it's attached.
    }

    // 4. Test Unequip
    Character->UnequipItem(EEquipmentSlot::Back);

    // Verify Removed
    TestEqual("EquippedActors count after remove", Character->EquippedActors.Num(), 0);

    return true;
}

#endif
