#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "InteractableInterface.h"
#include "RansumVehicle.generated.h"

/**
 * Base class for drivable vehicles (Player or Taxi).
 */
UCLASS()
class RANSUM_API ARansumVehicle : public AWheeledVehiclePawn, public IInteractableInterface
{
	GENERATED_BODY()

public:
    ARansumVehicle();

    // IInteractableInterface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;

    // Taxi Logic
    UFUNCTION(BlueprintCallable, Category = "Taxi")
    void DriveToLocation(FVector Destination);

    // Passenger Logic
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Vehicle")
    AActor* CurrentPassenger;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "Vehicle")
    FName PassengerSocketName = "PassengerSeat";
    
    // Camera Boom & Camera (Optional, usually in BP)
};
