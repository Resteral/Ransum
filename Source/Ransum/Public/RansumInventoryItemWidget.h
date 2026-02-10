#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumItemData.h"
#include "RansumInventoryItemWidget.generated.h"

class UImage;
class UTextBlock;
class UButton;

UCLASS()
class RANSUM_API URansumInventoryItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
    URansumItemData* ItemData;

    UPROPERTY(meta = (BindWidget))
    UImage* ItemIcon;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ItemName;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* ItemQuantity;

    UPROPERTY(meta = (BindWidget))
    UButton* UseButton;

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void Setup(URansumItemData* InItem, int32 InQuantity);

protected:
    virtual void NativeConstruct() override;

    UFUNCTION()
    void OnUseClicked();
};
