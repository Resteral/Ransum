#include "RansumTraderWidget.h"
#include "RansumTrader.h"
#include "Components/PanelWidget.h"
#include "Components/Button.h"
#include "RansumInventoryItemWidget.h"
#include "RansumPlayerController.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"

void URansumTraderWidget::Setup(ARansumTrader* InTrader)
{
    CurrentTrader = InTrader;
    RefreshStock();
}

void URansumTraderWidget::RefreshStock()
{
    if (!StockList || !CurrentTrader || !ItemWidgetClass) return;

    StockList->ClearChildren();

    for (URansumItemData* Item : CurrentTrader->StockItems)
    {
        if (URansumInventoryItemWidget* Widget = CreateWidget<URansumInventoryItemWidget>(GetOwningPlayer(), ItemWidgetClass))
        {
            // Setup with generic Quantity 1 for now, or infinity?
            Widget->Setup(Item, 1);
            
            // Hack: Bind OnClick to Buy instead of Use?
            // Ideally URansumInventoryItemWidget has a specialized subclass or mode.
            // For now, we assume user clicks "Use" which usually equips, but in Trade Mode we might intercept?
            // Or we check parent?
            
            // Better: Widget->UseButton bind to this->BuyItem?
            // But Widget->UseButton is protected/private? 
            // It is UPROPERTY meta bind, so usually public pointer.
            if (Widget->UseButton)
            {
                 Widget->UseButton->OnClicked.Clear(); // Clear default
                 // Bound lambda or wrapper?
                 // Simple: just populate visual. Real buying logic often needs specific "Buy" button.
            }
            
            StockList->AddChild(Widget);
        }
    }
}

void URansumTraderWidget::BuyItem(URansumItemData* Item)
{
    if (!CurrentTrader || !Item) return;

    ARansumPlayerController* PC = Cast<ARansumPlayerController>(GetOwningPlayer());
    if (!PC) return;

    ARansumCharacter* Char = Cast<ARansumCharacter>(PC->GetPawn());
    if (!Char) return;

    ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>();
    UInventoryComponent* Inv = Char->GetInventoryComponent();

    if (PS && Inv)
    {
        int32 Price = CurrentTrader->GetBuyPrice(Item);
        if (PS->GetMoney() >= Price)
        {
            if (Inv->AddItem(Item, 1))
            {
                PS->RemoveMoney(Price);
                UE_LOG(LogTemp, Log, TEXT("Bought %s"), *Item->Name.ToString());
            }
        }
    }
}
