#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/IHttpRequest.h"
#include "RansumAPISubsystem.generated.h"

USTRUCT(BlueprintType)
struct FMarketPriceData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "API")
    TMap<FString, float> Prices;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMarketPricesReceived, const FMarketPriceData&, MarketData);

/**
 * Subsystem to handle communication with External Backend (The "Dark Web").
 * Manages HTTP requests for Market Data and Persistence.
 */
UCLASS()
class RANSUM_API URansumAPISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    // --- Market Data ---
    UFUNCTION(BlueprintCallable, Category = "Ransum|API")
    void FetchMarketPrices();

    UPROPERTY(BlueprintAssignable, Category = "Ransum|API")
    FOnMarketPricesReceived OnMarketPricesReceived;

private:
    void OnFetchMarketPricesResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);
};
