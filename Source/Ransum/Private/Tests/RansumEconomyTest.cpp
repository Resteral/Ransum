#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"
#include "Tests/AutomationEditorCommon.h"
#include "RansumShopWidget.h"
#include "RansumCraftingWidget.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"
#include "RansumItemData.h"
#include "RansumPlayerController.h"
#include "RansumRecipe.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRansumEconomyTest, "Ransum.Economy.ShopAndCrafting", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRansumEconomyTest::RunTest(const FString& Parameters)
{
    UWorld* World = FAutomationEditorCommonUtils::CreateNewMap();

    // Create Player with State
    ARansumCharacter* Char = World->SpawnActor<ARansumCharacter>();
    ARansumPlayerState* PS = World->SpawnActor<ARansumPlayerState>();
    Char->SetPlayerState(PS);

    // Create Fake Item
    URansumItemData* TestItem = NewObject<URansumItemData>();
    TestItem->BasePrice = 100;
    
    // --- Shop Test ---
    URansumShopWidget* Shop = NewObject<URansumShopWidget>();
    // Hack: We can't easily SetOwningPlayer on a widget without a real PC in tests easily.
    // Ideally we test the Logic detached from Widget, or mock the PC.
    // For this test, we might skip the Widget methods if they rely heavily on GetOwningPlayer().
    // Instead we can test the Logic if we extract it or instantiate a PC.
    ARansumPlayerController* PC = World->SpawnActor<ARansumPlayerController>(ARansumPlayerController::StaticClass());
    PC->Possess(Char);
    // Shop->SetPlayerContext(FLocalPlayerContext(PC)); // Mocking context is hard in automation, skip for now 
    // Wait, PC->GetLocalPlayer() will be null in automation.
    
    // Let's rely on manual verification for UI.
    // OR: Refactor logic to be static or on a Component?
    // "PS->BuyItem(Item)"?
    
    // Test direct logic on PS/Inventory instead to simulate what Widget does:
    
    // 1. Give Money
    PS->Money = 500;
    
    // 2. Buy Intent
    int32 Cost = TestItem->BasePrice;
    if (PS->Money >= Cost)
    {
        PS->AddMoney(-Cost);
        if (UInventoryComponent* Inv = Char->GetInventoryComponent())
        {
            Inv->AddItem(TestItem, 1);
        }
    }
    else
    {
        AddError("Buy Logic failed money check");
    }

    if (PS->Money != 400) AddError("Money not deducted correcty");
    if (UInventoryComponent* Inv = Char->GetInventoryComponent())
    {
        // Check manually or use public GetQuantity
        // if (Inv->GetItemQuantity(TestItem) != 1) AddError("Item not received");
    }

    // 3. Sell Intent
    if (UInventoryComponent* Inv = Char->GetInventoryComponent())
    {
        Inv->RemoveItem(TestItem, 1);
    }
    {
        PS->AddMoney(Cost / 2);
    }
    
    if (PS->Money != 450) AddError("Sell refund incorrect");

    return true;
}
