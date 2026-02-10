#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "RansumTaxiController.generated.h"

/**
 * AI Controller for the Taxi.
 * Handles pathfinding and input simulation (Steering/Throttle).
 */
UCLASS()
class RANSUM_API ARansumTaxiController : public AAIController
{
	GENERATED_BODY()
	
public:
    ARansumTaxiController();
    
    virtual void Tick(float DeltaTime) override;
    
    UFUNCTION(BlueprintCallable, Category = "Taxi")
    void DriveTo(FVector Dest);

protected:
    UPROPERTY(VisibleAnywhere, Category = "Taxi")
    FVector CurrentDestination;
    
    bool bIsDriving;
    
    // Simple Pathfinding
    UPROPERTY()
    class UNavigationPath* CurrentPath;
};
