#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RansumVehicle.h"
#include "RansumTaxiSubsystem.generated.h"

/**
 * Manages fetching Taxis.
 */
UCLASS()
class RANSUM_API URansumTaxiSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category = "Taxi")
    void RequestTaxi(FVector PickupLocation);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Taxi")
    TSubclassOf<ARansumVehicle> TaxiClass;

private:
   // Track active taxis?
   UPROPERTY()
   TArray<ARansumVehicle*> ActiveTaxis;
};
