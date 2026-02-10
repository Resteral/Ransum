#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumReputationTypes.h"
#include "RansumTrader.generated.h"

UCLASS()
class RANSUM_API ARansumTrader : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumTrader();

protected:
	virtual void BeginPlay() override;

public:	
    // IInteractableInterface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;


    
    // UI Integration
    UFUNCTION(BlueprintCallable, Category = "Trade")
    void OpenTradingMenu(AActor* Interactor);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade|Reputation")
    ERansumFaction RequiredFaction = ERansumFaction::Civilian;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade|Reputation")
    int32 MinReputation = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade")
	TArray<class URansumItemData*> StockItems; // Simple list for now. Prices from ItemData or Override?

    // Price Multiplier?
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trade")
    float SellMultiplier = 0.5f;
    
    // Function to calculate buy price for an item
    UFUNCTION(BlueprintCallable, Category = "Trade")
    int32 GetBuyPrice(class URansumItemData* Item);

    // --- Dynamic Market ---
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Trade|Market")
    TMap<FString, float> MarketMultipliers;

    UFUNCTION()
    void OnMarketPricesReceived(const struct FMarketPriceData& MarketData);
    // ---------------------
};
