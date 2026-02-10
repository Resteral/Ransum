#include "RansumRaidWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "RansumPlayerState.h"
#include "RansumProperty.h"
#include "RansumGameMode.h"
#include "RansumRaidManager.h"
#include "GameFramework/PlayerController.h"

void URansumRaidWidget::NativeConstruct()
{
    Super::NativeConstruct();
    UpdateState();
}

void URansumRaidWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    UpdateState(); // Poll every frame or throttling? 
    // Optimization: throttling effectively done by tick rate, but could be timer based. Frame is fine for UI.
}

void URansumRaidWidget::UpdateState()
{
    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>();
    if (!PS) return;

    // Check for Active Raid first (High Priority)
    if (ARansumGameMode* GM = GetWorld()->GetAuthGameMode<ARansumGameMode>())
    {
        if (GM->RaidManager && GM->RaidManager->bRaidActive)
        {
            // Is it OUR property?
            if (GM->RaidManager->ActiveRaidProperty && PS->OwnedProperties.Contains(GM->RaidManager->ActiveRaidProperty))
            {
                if (AlertText)
                {
                    AlertText->SetText(FText::FromString("WARNING: YOUR PROPERTY IS UNDER ATTACK!"));
                    AlertText->SetColorAndOpacity(FLinearColor::Red);
                    AlertText->SetVisibility(ESlateVisibility::Visible);
                }
                if (PropertyNameText)
                {
                    PropertyNameText->SetText(GM->RaidManager->ActiveRaidProperty->PropertyName);
                }
                return; // Priority display
            }
        }
    }

    // Check Heat levels
    ARansumProperty* HighestHeatProp = nullptr;
    float MaxHeatVal = 0.0f;

    for (ARansumProperty* Prop : PS->OwnedProperties)
    {
        if (Prop && Prop->CurrentHeat > 0)
        {
             if (Prop->CurrentHeat > MaxHeatVal)
             {
                 MaxHeatVal = Prop->CurrentHeat;
                 HighestHeatProp = Prop;
             }
        }
    }

    // Update UI based on worst property
    if (HighestHeatProp)
    {
        if (AlertText)
        {
            AlertText->SetVisibility(ESlateVisibility::Hidden); // Hide warning if no active raid
        }

        if (HeatBar)
        {
            float Pct = MaxHeatVal / HighestHeatProp->MaxHeat;
            HeatBar->SetPercent(Pct);
        }

        if (PropertyNameText)
        {
            PropertyNameText->SetText(HighestHeatProp->PropertyName);
        }
    }
    else
    {
        // Safe
        if (AlertText) AlertText->SetVisibility(ESlateVisibility::Hidden);
        if (HeatBar) HeatBar->SetPercent(0.0f);
        if (PropertyNameText) PropertyNameText->SetText(FText::FromString("Safe"));
    }
}
