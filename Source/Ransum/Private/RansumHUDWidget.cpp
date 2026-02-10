#include "RansumHUDWidget.h"
#include "Components/TextBlock.h"
#include "Components/TextBlock.h"
#include "Components/PanelWidget.h"
#include "RansumInventoryItemWidget.h"
#include "RansumRaidWidget.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"
#include "RansumCharacter.h"

void URansumHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (RaidWidgetClass)
    {
        RaidWidget = CreateWidget<URansumRaidWidget>(GetOwningPlayer(), RaidWidgetClass);
        if (RaidWidget)
        {
            RaidWidget->AddToViewport(); 
            // NOTE: AddToViewport puts it on screen independently.
            // If we want it INSIDE the HUD layout, we should use a bind widget (UPROPERTY(meta = (BindWidgetOptional))) 
            // OR add it to a container in the HUD.
            // But since RaidWidget is an overlay alert, Viewport is fine for now, 
            // or we add it to this widget if we had a Panel.
            // Actually, usually easier to have it as a child of HUD if we want to manage it together.
            // Let's assume for now Viewport overlay is desired behavior for Alert.
        }
    }
}

void URansumHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // Auto-update Stats
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
        {
            UpdateStats(PS);
        }
        
        // Polling Inventory? Ideally event-driven.
        // For simplicity, we can check dirty flag or update periodically.
        // Let's rely on RefreshInventory being called manually or logic in BP binding.
    }
}

void URansumHUDWidget::UpdateStats(ARansumPlayerState* PS)
{
    if (!PS) return;

    if (MoneyText)
    {
        MoneyText->SetText(FText::FromString(FString::Printf(TEXT("$%d"), PS->GetMoney())));
    }
    
    if (WantedText)
    {
        WantedText->SetText(FText::FromString(FString::Printf(TEXT("Wanted: %d"), PS->WantedLevel)));
    }

    if (ReputationText)
    {
        int32 CivRep = PS->GetReputation(ERansumFaction::Civilian);
        int32 PolRep = PS->GetReputation(ERansumFaction::Police);
        int32 CartelRep = PS->GetReputation(ERansumFaction::Cartel);
        
        ReputationText->SetText(FText::FromString(FString::Printf(TEXT("P: %d | C: %d | $: %d"), PolRep, CivRep, CartelRep)));
    }
}

void URansumHUDWidget::RefreshInventory(const TArray<FInventoryItem>& Items)
{
    if (!InventoryList || !ItemWidgetClass) return;

    InventoryList->ClearChildren();

    for (const FInventoryItem& Item : Items)
    {
        if (!Item.ItemData) continue;

        if (URansumInventoryItemWidget* Widget = CreateWidget<URansumInventoryItemWidget>(GetOwningPlayer(), ItemWidgetClass))
        {
            Widget->Setup(Item.ItemData, Item.Quantity);
            InventoryList->AddChild(Widget);
        }
    }
}

void URansumHUDWidget::PlayHitMarker()
{
    if (HitMarkerAnim)
    {
        PlayAnimation(HitMarkerAnim);
    }
}

void URansumHUDWidget::ToggleSkillMenu()
{
    if (!SkillWidget && SkillWidgetClass)
    {
        SkillWidget = CreateWidget<URansumSkillWidget>(GetOwningPlayer(), SkillWidgetClass);
    }
    
    if (SkillWidget)
    {
        if (SkillWidget->IsInViewport())
        {
            SkillWidget->RemoveFromParent();
        }
        else
        {
            SkillWidget->AddToViewport();
            SkillWidget->RefreshUI();
        }
    }
}

void URansumHUDWidget::ToggleQuestMenu()
{
    if (!QuestWidget && QuestWidgetClass)
    {
        QuestWidget = CreateWidget<URansumQuestWidget>(GetOwningPlayer(), QuestWidgetClass);
    }
    
    if (QuestWidget)
    {
        if (QuestWidget->IsInViewport())
        {
            QuestWidget->RemoveFromParent();
        }
        else
        {
            QuestWidget->AddToViewport();
            QuestWidget->RefreshUI();
        }
    }
}
