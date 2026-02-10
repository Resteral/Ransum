#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumItemData.h"
#include "RansumShopWidget.generated.h"

/**
 * UI for Buying/Selling Items.
 */
UCLASS()
class RANSUM_API URansumShopWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "Ransum|Shop")
    void BuyItem(URansumItemData* Item, int32 Quantity);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Shop")
    void SellItem(URansumItemData* Item, int32 Quantity);

    UFUNCTION(BlueprintCallable, Category = "Ransum|Shop")
    bool CanBuy(URansumItemData* Item, int32 Quantity);
    
    // Merchant Inventory Stock
    UPROPERTY(BlueprintReadWrite, Category = "Ransum|Shop")
    TArray<URansumItemData*> MerchantStock;
};
