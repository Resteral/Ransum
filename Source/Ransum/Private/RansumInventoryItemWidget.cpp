#include "RansumInventoryItemWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "RansumCharacter.h"
#include "Kismet/GameplayStatics.h"

void URansumInventoryItemWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (UseButton)
    {
        UseButton->OnClicked.AddDynamic(this, &URansumInventoryItemWidget::OnUseClicked);
    }
}

void URansumInventoryItemWidget::Setup(URansumItemData* InItem, int32 InQuantity)
{
    ItemData = InItem;
    
    if (ItemName && InItem)
    {
        ItemName->SetText(InItem->Name);
    }
    
    if (ItemQuantity)
    {
        ItemQuantity->SetText(FText::AsNumber(InQuantity));
    }

    if (ItemIcon && InItem && InItem->Icon)
    {
        ItemIcon->SetBrushFromTexture(InItem->Icon);
    }
}

void URansumInventoryItemWidget::OnUseClicked()
{
    if (!ItemData) return;

    // Get Player Character
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumCharacter* Char = Cast<ARansumCharacter>(PC->GetPawn()))
        {
            // Call Use RPC? Or Equip?
            // For now, let's call TryFishing if Rod, or Equip otherwise.
            // Simplified: Char->EquipItem(ItemData);
            
            // If it's a rod:
            if (ItemData->bIsFishingRod)
            {
               // Do nothing specific, just equip if compatible or trigger logic.
               // Currently fishing is toggle via TryFishing.
               // Maybe "Equip" just holds it.
            }

            Char->EquipItem(ItemData);
        }
    }
}
