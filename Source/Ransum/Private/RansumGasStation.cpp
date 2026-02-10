#include "RansumGasStation.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"
#include "RansumVehicle.h"
#include "TimerManager.h"

ARansumGasStation::ARansumGasStation() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(500.0f, 500.0f, 200.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  FuelPrice = 3.5f;
  RefuelRate = 10.0f;
  CurrentRefuelingVehicle = nullptr;
}

void ARansumGasStation::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateGasStation();
  }

  // Spawn fuel pumps
  for (const FVector &PumpLocation : FuelPumpLocations) {
    // TODO: Spawn fuel pump actors at locations
  }
}

void ARansumGasStation::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  // Check if player is in a vehicle
  // TODO: Implement GetVehicle() method in ARansumCharacter
  // ARansumVehicle *Vehicle = Cast<ARansumVehicle>(Character->GetVehicle());
  // if (Vehicle && CanRefuel(Vehicle)) {
  //   StartRefueling(Vehicle);
  // } else {
  // Open convenience store
  OpenStore(Character);
  // }
}

FText ARansumGasStation::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to refuel or enter store");
}

void ARansumGasStation::StartRefueling(ARansumVehicle *Vehicle) {
  if (!Vehicle || CurrentRefuelingVehicle) {
    return;
  }

  CurrentRefuelingVehicle = Vehicle;

  // Start refuel timer
  GetWorld()->GetTimerManager().SetTimer(RefuelTimerHandle, this,
                                         &ARansumGasStation::RefuelTick,
                                         0.1f, // Tick every 0.1 seconds
                                         true);

  UE_LOG(LogTemp, Log, TEXT("Gas Station: Started refueling vehicle"));
}

void ARansumGasStation::StopRefueling() {
  if (RefuelTimerHandle.IsValid()) {
    GetWorld()->GetTimerManager().ClearTimer(RefuelTimerHandle);
  }

  CurrentRefuelingVehicle = nullptr;
  UE_LOG(LogTemp, Log, TEXT("Gas Station: Stopped refueling"));
}

bool ARansumGasStation::CanRefuel(ARansumVehicle *Vehicle) const {
  if (!Vehicle) {
    return false;
  }

  // Check if vehicle needs fuel (assuming vehicle has fuel system)
  // TODO: Implement vehicle fuel check
  return true;
}

void ARansumGasStation::RefuelTick() {
  if (!CurrentRefuelingVehicle) {
    StopRefueling();
    return;
  }

  // Add fuel to vehicle
  float FuelAmount = RefuelRate * 0.1f; // 0.1 second tick
  // TODO: CurrentRefuelingVehicle->AddFuel(FuelAmount);

  // Charge player
  ARansumCharacter *Driver =
      Cast<ARansumCharacter>(CurrentRefuelingVehicle->GetInstigator());
  if (Driver && Driver->GetPlayerState<ARansumPlayerState>()) {
    ARansumPlayerState *PS = Driver->GetPlayerState<ARansumPlayerState>();
    float Cost = FuelAmount * FuelPrice;

    if (!PS->RemoveMoney(static_cast<int32>(Cost))) {
      // Player out of money, stop refueling
      StopRefueling();
      UE_LOG(LogTemp, Warning,
             TEXT("Gas Station: Player out of money, stopped refueling"));
    }
  }

  // Check if vehicle is full
  // TODO: if (CurrentRefuelingVehicle->IsFuelFull()) { StopRefueling(); }
}

void ARansumGasStation::OpenStore(ARansumCharacter *Customer) {
  if (!Customer) {
    return;
  }

  // TODO: Open store UI widget showing StoreInventory
  UE_LOG(LogTemp, Log, TEXT("Gas Station: Opening store for customer"));
}
