#include "RansumShopWidget.h"
#include "RansumPlayerController.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"

bool URansumShopWidget::CanBuy(URansumItemData* Item, int32 Quantity)
{
    if (!Item) return false;
    
    int32 TotalCost = Item->BasePrice * Quantity;
    
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
        {
            return PS->Money >= TotalCost;
        }
    }
    return false;
}

void URansumShopWidget::BuyItem(URansumItemData* Item, int32 Quantity)
{
    if (!CanBuy(Item, Quantity)) return;

    APawn* Pawn = GetOwningPlayerPawn();
    if (!Pawn) return;

    UInventoryComponent* Inv = Pawn->FindComponentByClass<UInventoryComponent>();
    if (Inv)
    {
        int32 TotalCost = Item->BasePrice * Quantity;
        
        // Deduct Money
        if (ARansumPlayerState* PS = GetOwningPlayer()->GetPlayerState<ARansumPlayerState>())
        {
            PS->AddMoney(-TotalCost);
        }

        // Give Item
        Inv->AddItem(Item, Quantity);
    }
}

void URansumShopWidget::SellItem(URansumItemData* Item, int32 Quantity)
{
    if (!Item) return;

    APawn* Pawn = GetOwningPlayerPawn();
    if (!Pawn) return;

    UInventoryComponent* Inv = Pawn->FindComponentByClass<UInventoryComponent>();
    if (Inv)
    {
        if (Inv->RemoveItem(Item, Quantity))
        {
            // Refund Money (maybe 50% price?)
            int32 Refund = (Item->BasePrice / 2) * Quantity;
            
            if (ARansumPlayerState* PS = GetOwningPlayer()->GetPlayerState<ARansumPlayerState>())
            {
                PS->AddMoney(Refund);
            }
        }
    }
}
