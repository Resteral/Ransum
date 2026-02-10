#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/UserWidget.h"
#include "InventoryTypes.h"
#include "RansumSkillWidget.h"
#include "RansumQuestWidget.h"
#include "RansumRaidWidget.h"
#include "RansumHUDWidget.generated.h"

class UTextBlock;
class UPanelWidget;
class UImage; // Crosshair
class UWidgetAnimation; // Hit Marker

UCLASS()
class RANSUM_API URansumHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(meta = (BindWidget))
    UTextBlock* MoneyText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* WantedText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ReputationText; // Multiline or Formatted string "Pol: 0 | Cartel: 100"

    UPROPERTY(meta = (BindWidget))
    UPanelWidget* InventoryList; // WrapBox or VerticalBox
    
    // --- Combat Polsh ---
    UPROPERTY(meta = (BindWidget))
    UImage* CrosshairImage;

    UPROPERTY(Transient, meta = (BindWidgetAnim))
    UWidgetAnimation* HitMarkerAnim;
    // --------------------

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class URansumInventoryItemWidget> ItemWidgetClass;

    // --- New Menus ---
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class URansumSkillWidget> SkillWidgetClass;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class URansumQuestWidget> QuestWidgetClass;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class URansumRaidWidget> RaidWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class URansumSkillWidget* SkillWidget;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class URansumQuestWidget* QuestWidget;
    
    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class URansumRaidWidget* RaidWidget;

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleSkillMenu();

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleQuestMenu();
    // ----------------

    UFUNCTION(BlueprintCallable, Category = "UI")
    void RefreshInventory(const TArray<FInventoryItem>& Items);

    UFUNCTION(BlueprintCallable, Category = "UI")
    void UpdateStats(class ARansumPlayerState* PlayerState);

    UFUNCTION(BlueprintCallable, Category = "UI")
    void PlayHitMarker();

    UFUNCTION(BlueprintImplementableEvent, Category = "UI")
    void ShowNotification(const FText& Message, FLinearColor Color);

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
