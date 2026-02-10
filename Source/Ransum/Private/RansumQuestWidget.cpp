#include "RansumQuestWidget.h"
#include "Components/TextBlock.h"
#include "Components/PanelWidget.h"
#include "RansumPlayerState.h"
#include "RansumQuestComponent.h"
#include "GameFramework/PlayerController.h"

void URansumQuestWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
        {
            if (PS->QuestComponent)
            {
                PS->QuestComponent->OnQuestCompleted.AddDynamic(this, &URansumQuestWidget::OnQuestCompleted);
            }
        }
    }
    RefreshUI();
}

void URansumQuestWidget::OnQuestCompleted(URansumQuestData* Quest)
{
    RefreshUI();
}

void URansumQuestWidget::RefreshUI()
{
    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>();
    if (!PS || !PS->QuestComponent) return;

    // List Active Quests
    if (ActiveQuestList)
    {
        ActiveQuestList->ClearChildren();
        
        for (const FActiveQuest& AQ : PS->QuestComponent->ActiveQuests)
        {
            if (AQ.Data)
            {
                // Create Quest Item Widget (Placeholder: constructing TextBlock directly for simplicity)
                // In real implementation: CreateWidget<URansumQuestItemWidget>...
                
                UTextBlock* Text = NewObject<UTextBlock>(ActiveQuestList);
                if (Text)
                {
                    Text->SetText(AQ.Data->QuestName);
                    ActiveQuestList->AddChild(Text);
                }
            }
        }
    }
}
