#include "RansumCarDealership.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"
#include "RansumVehicle.h"


ARansumCarDealership::ARansumCarDealership() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(1200.0f, 1200.0f, 400.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  TestDriveDuration = 60.0f;
  TestDriveSpawnPoint = FVector(2000.0f, 0.0f, 100.0f);
}

void ARansumCarDealership::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateCarDealership();
  }

  // Spawn showroom vehicles
  SpawnShowroomVehicles();
}

void ARansumCarDealership::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  BrowseVehicles(Character);
}

FText ARansumCarDealership::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to browse vehicles");
}

void ARansumCarDealership::BrowseVehicles(ARansumCharacter *Customer) {
  if (!Customer) {
    return;
  }

  // TODO: Open dealership UI showing AvailableVehicles
  UE_LOG(LogTemp, Log, TEXT("Dealership: Customer browsing %d vehicles"),
         AvailableVehicles.Num());
}

bool ARansumCarDealership::PurchaseVehicle(ARansumCharacter *Buyer,
                                           int32 VehicleIndex) {
  if (!Buyer || !AvailableVehicles.IsValidIndex(VehicleIndex)) {
    return false;
  }

  const FDealershipVehicle &Vehicle = AvailableVehicles[VehicleIndex];
  ARansumPlayerState *PS = Buyer->GetPlayerState<ARansumPlayerState>();

  if (!PS) {
    return false;
  }

  if (PS->RemoveMoney(Vehicle.Price)) {
    // Spawn vehicle for player
    FVector SpawnLocation = GetActorLocation() + TestDriveSpawnPoint;
    FRotator SpawnRotation = GetActorRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    ARansumVehicle *NewVehicle = GetWorld()->SpawnActor<ARansumVehicle>(
        Vehicle.VehicleClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (NewVehicle) {
      UE_LOG(LogTemp, Log, TEXT("Dealership: Sold %s for $%d"),
             *Vehicle.VehicleName, Vehicle.Price);
      return true;
    }
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Dealership: Customer cannot afford vehicle ($%d)"),
           Vehicle.Price);
  }

  return false;
}

void ARansumCarDealership::StartTestDrive(ARansumCharacter *Driver,
                                          int32 VehicleIndex) {
  if (!Driver || !AvailableVehicles.IsValidIndex(VehicleIndex)) {
    return;
  }

  // Check if already test driving
  if (ActiveTestDrives.Contains(Driver)) {
    UE_LOG(LogTemp, Warning,
           TEXT("Dealership: Already test driving a vehicle"));
    return;
  }

  const FDealershipVehicle &Vehicle = AvailableVehicles[VehicleIndex];

  // Spawn test drive vehicle
  FVector SpawnLocation = GetActorLocation() + TestDriveSpawnPoint;
  FRotator SpawnRotation = GetActorRotation();

  FActorSpawnParameters SpawnParams;
  SpawnParams.SpawnCollisionHandlingOverride =
      ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

  ARansumVehicle *TestVehicle = GetWorld()->SpawnActor<ARansumVehicle>(
      Vehicle.VehicleClass, SpawnLocation, SpawnRotation, SpawnParams);

  if (TestVehicle) {
    ActiveTestDrives.Add(Driver, TestVehicle);
    UE_LOG(LogTemp, Log, TEXT("Dealership: Started test drive of %s"),
           *Vehicle.VehicleName);

    // TODO: Set timer to end test drive after TestDriveDuration
  }
}

void ARansumCarDealership::EndTestDrive(ARansumCharacter *Driver) {
  if (!Driver || !ActiveTestDrives.Contains(Driver)) {
    return;
  }

  ARansumVehicle *TestVehicle = ActiveTestDrives[Driver];
  if (TestVehicle && IsValid(TestVehicle)) {
    TestVehicle->Destroy();
  }

  ActiveTestDrives.Remove(Driver);
  UE_LOG(LogTemp, Log, TEXT("Dealership: Test drive ended"));
}

void ARansumCarDealership::SpawnShowroomVehicles() {
  // Spawn display vehicles in showroom
  for (int32 i = 0;
       i < AvailableVehicles.Num() && i < ShowroomDisplayLocations.Num(); i++) {
    const FDealershipVehicle &Vehicle = AvailableVehicles[i];
    FVector DisplayLocation = GetActorLocation() + ShowroomDisplayLocations[i];

    // TODO: Spawn static mesh actors for display
    UE_LOG(LogTemp, Log, TEXT("Dealership: Displaying %s at showroom"),
           *Vehicle.VehicleName);
  }
}
