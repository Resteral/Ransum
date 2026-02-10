#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumQuestData.h"
#include "RansumQuestWidget.generated.h"

class UTextBlock;
class UPanelWidget;

/**
 * Widget for the Quest Log
 */
UCLASS()
class RANSUM_API URansumQuestWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(meta = (BindWidgetOptional))
    UPanelWidget* ActiveQuestList;

    UPROPERTY(meta = (BindWidgetOptional))
    UPanelWidget* CompletedQuestList;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* SelectedQuestTitle;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* SelectedQuestDescription;
    
    // --- Actions ---
    UFUNCTION(BlueprintCallable, Category = "Quests")
    void RefreshUI();

    UFUNCTION()
    void OnQuestCompleted(URansumQuestData* Quest);

protected:
    virtual void NativeConstruct() override;
};
