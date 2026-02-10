#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumTraderWidget.generated.h"

class ARansumTrader;
class UPanelWidget;
class ARansumPlayerController;

UCLASS()
class RANSUM_API URansumTraderWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UPROPERTY(BlueprintReadOnly, Category = "Trade")
    ARansumTrader* CurrentTrader;

    UPROPERTY(meta = (BindWidget))
    UPanelWidget* StockList;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<class URansumInventoryItemWidget> ItemWidgetClass; // Reusing Item Widget, but might need "TradingItemWidget" with Price?

    UFUNCTION(BlueprintCallable, Category = "Trade")
    void Setup(ARansumTrader* InTrader);

    UFUNCTION(BlueprintCallable, Category = "Trade")
    void BuyItem(class URansumItemData* Item);

protected:
    void RefreshStock();
};
