#include "RansumTaxiSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "RansumVehicle.h"

void URansumTaxiSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    // Default class load? Or set via Blueprint inheriting from subsystem? 
    // Subsystems can't easily have BP defaults set in Editor unless DataAsset used.
    // For now we assume the Caller (GameMode/PlayerController) sets the class or we hardcode a LoadObject.
}

void URansumTaxiSubsystem::RequestTaxi(FVector PickupLocation)
{
    UWorld* World = GetWorld();
    if (!World) return;

    // 1. Find Spawn Point (Nearest Road?)
    // Uses NavMesh to find a point near Pickup that is "Road"
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(World);
    FVector SpawnLoc = PickupLocation + FVector(1000, 0, 50); // Offset for now
    
    if (NavSys)
    {
        FNavLocation Result;
        if (NavSys->GetRandomPointInNavigableRadius(PickupLocation, 2000.0f, Result))
        {
            SpawnLoc = Result.Location + FVector(0,0,50);
        }
    }

    // 2. Spawn Taxi
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    if (TaxiClass)
    {
        ARansumVehicle* Taxi = World->SpawnActor<ARansumVehicle>(TaxiClass, SpawnLoc, FRotator::ZeroRotator, SpawnParams);
        if (Taxi)
        {
            ActiveTaxis.Add(Taxi);
            Taxi->DriveToLocation(PickupLocation);
            UE_LOG(LogTemp, Log, TEXT("Taxi Dispatched to %s"), *PickupLocation.ToString());
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("TaxiClass not set in Subsystem!"));
    }
}
