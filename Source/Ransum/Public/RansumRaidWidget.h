#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumRaidWidget.generated.h"

class UTextBlock;
class UProgressBar;

/**
 * Widget to monitor Owned Properties for Heat/Raid Status
 */
UCLASS()
class RANSUM_API URansumRaidWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* AlertText;

    UPROPERTY(meta = (BindWidgetOptional))
    UProgressBar* HeatBar;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* PropertyNameText;

    // Logic
    UFUNCTION(BlueprintCallable, Category = "Raid UI")
    void UpdateState();

protected:
    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
};
