#include "RansumSkillWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "RansumPlayerState.h"
#include "RansumSkillComponent.h"
#include "GameFramework/PlayerController.h"

void URansumSkillWidget::NativeConstruct()
{
    Super::NativeConstruct();
    
    if (APlayerController* PC = GetOwningPlayer())
    {
        if (ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>())
        {
            if (PS->SkillComponent)
            {
                PS->SkillComponent->OnLevelUp.AddDynamic(this, &URansumSkillWidget::OnLevelUp);
                PS->SkillComponent->OnSkillUnlocked.AddDynamic(this, &URansumSkillWidget::OnSkillUnlocked);
            }
        }
    }
    
    RefreshUI();
}

void URansumSkillWidget::OnLevelUp(int32 NewLevel)
{
    RefreshUI();
}

void URansumSkillWidget::OnSkillUnlocked(URansumSkillData* Skill, int32 Level)
{
    RefreshUI();
}

void URansumSkillWidget::RefreshUI()
{
    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>();
    if (!PS || !PS->SkillComponent) return;

    if (XPText)
    {
        XPText->SetText(FText::Format(FText::FromString(TEXT("XP: {0}")), PS->SkillComponent->XP));
    }

    if (CurrentLevelText)
    {
        CurrentLevelText->SetText(FText::Format(FText::FromString(TEXT("Level: {0}")), PS->SkillComponent->Level));
    }

    if (AvailablePointsText)
    {
        AvailablePointsText->SetText(FText::Format(FText::FromString(TEXT("Points: {0}")), PS->SkillComponent->SkillPoints));
    }

    // Note: Skill Tree Nodes are usually static in layout or generated.
    // To refresh individual nodes, we'd need references to their sub-widgets.
    // For now, this baseline refresh updates the header stats.
}

void URansumSkillWidget::OnSkillNodeClicked(URansumSkillData* Skill)
{
    if (!Skill) return;

    APlayerController* PC = GetOwningPlayer();
    if (!PC) return;

    ARansumPlayerState* PS = PC->GetPlayerState<ARansumPlayerState>();
    if (PS && PS->SkillComponent)
    {
        PS->SkillComponent->TryUnlockSkill(Skill);
        RefreshUI(); // Update instant feedback
    }
}
