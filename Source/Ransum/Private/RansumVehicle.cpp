#include "RansumVehicle.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "RansumTaxiController.h"

ARansumVehicle::ARansumVehicle()
{
    bReplicates = true;
}

void ARansumVehicle::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumVehicle, CurrentPassenger);
}

FText ARansumVehicle::GetInteractionPrompt_Implementation()
{
    if (CurrentPassenger)
    {
         return NSLOCTEXT("Ransum", "VehicleFull", "Vehicle Full");
    }
    return NSLOCTEXT("Ransum", "EnterVehicle", "Enter Vehicle");
}

void ARansumVehicle::Interact_Implementation(AActor* Interactor)
{
    // Enter / Exit logic
    // For now, assuming Interactor is a Player intending to ride as PASSENGER or DRIVER?
    // If Taxi -> Passenger. If Owned -> Driver.
    // Let's implement simple Passenger entry for Taxi.
    
    APawn* PawnAndInteractor = Cast<APawn>(Interactor);
    if (!PawnAndInteractor) return;

    if (CurrentPassenger == nullptr)
    {
        // Hop In
        CurrentPassenger = PawnAndInteractor;
        
        // Disable Pawn Collision/Movement
        PawnAndInteractor->SetActorEnableCollision(false);
        PawnAndInteractor->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, PassengerSocketName);
        
        // Hide Pawn Mesh? Or sit animation?
    }
    else if (CurrentPassenger == PawnAndInteractor)
    {
        // Hop Out
        CurrentPassenger = nullptr;
        PawnAndInteractor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
        PawnAndInteractor->SetActorEnableCollision(true);
        // Teleport to side
        PawnAndInteractor->SetActorLocation(GetActorLocation() + GetActorRightVector() * 200.0f + FVector(0,0,100));
    }
}

void ARansumVehicle::DriveToLocation(FVector Destination)
{
    if (AController* C = GetController())
    {
        if (ARansumTaxiController* TaxiAI = Cast<ARansumTaxiController>(C))
        {
            TaxiAI->DriveTo(Destination);
        }
    }
}
