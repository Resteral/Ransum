#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumSkillData.h"
#include "RansumSkillWidget.generated.h"

class UTextBlock;
class UButton;
class UImage;
class UPanelWidget;

/**
 * Widget for the Skill Tree
 */
UCLASS()
class RANSUM_API URansumSkillWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(meta = (BindWidget))
    UTextBlock* AvailablePointsText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* CurrentLevelText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* XPText;

    // Container for Skill Nodes (if dynamic)
    UPROPERTY(meta = (BindWidgetOptional))
    UPanelWidget* SkillTreeContainer;

    // --- Actions ---
    UFUNCTION(BlueprintCallable, Category = "Skills")
    void RefreshUI();

    UFUNCTION(BlueprintCallable, Category = "Skills")
    void OnSkillNodeClicked(URansumSkillData* Skill);

    UFUNCTION()
    void OnLevelUp(int32 NewLevel);

    UFUNCTION()
    void OnSkillUnlocked(URansumSkillData* Skill, int32 Level);

protected:
    virtual void NativeConstruct() override;
};
