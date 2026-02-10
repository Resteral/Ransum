#if WITH_EDITOR
#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "InventoryComponent.h"
#include "RansumItemData.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumInventoryTest, "Ransum.Inventory.StackingLogic", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumInventoryTest::RunTest(const FString& Parameters)
{
    // Create Component
    UInventoryComponent* InventoryComp = NewObject<UInventoryComponent>();
    InventoryComp->Capacity = 10;
    
    // Create Dummy Item Data
    URansumItemData* TestItem = NewObject<URansumItemData>();
    TestItem->MaxStack = 5;
    TestItem->Name = FText::FromString("Test Item");
    
    // Test Add 3 (Should be [3])
    bool bSuccess = InventoryComp->AddItem(TestItem, 3);
    TestTrue("Added 3 items", bSuccess);
    if (InventoryComp->Items.Num() != 1) return false;
    TestEqual("Item Quantity", InventoryComp->Items[0].Quantity, 3);
    
    // Test Add 3 more (Should be [5, 1])
    bSuccess = InventoryComp->AddItem(TestItem, 3); 
    TestTrue("Added 3 more items", bSuccess);
    TestEqual("Inventory Stacks", InventoryComp->Items.Num(), 2);
    
    if (InventoryComp->Items.Num() >= 1)
        TestEqual("First Stack Maxed", InventoryComp->Items[0].Quantity, 5);
    if (InventoryComp->Items.Num() >= 2)
        TestEqual("Second Stack Remainder", InventoryComp->Items[1].Quantity, 1);

    // Test Remove 2 (Should be [5, 1] - 2 -> [4]) ??? 
    // Remove logic in cpp: removes from end? 
    // "for (int32 i = Items.Num() - 1; i >= 0; --i)" -> Removes from last stack first.
    // So [5, 1] remove 2 -> [5, -1] -> [5]? No.
    // 1 removed from index 1. Remaining to remove: 1.
    // 1 removed from index 0. Stack becomes 4.
    // Result: [4].
    
    bSuccess = InventoryComp->RemoveItem(TestItem, 2);
    TestTrue("Removed 2 items", bSuccess);
    TestEqual("Stacks after remove", InventoryComp->Items.Num(), 1);
    if (InventoryComp->Items.Num() >= 1)
        TestEqual("Remaining Quantity", InventoryComp->Items[0].Quantity, 4);
    
    return true;
}

#endif
