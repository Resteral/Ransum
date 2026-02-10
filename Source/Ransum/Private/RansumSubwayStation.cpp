#include "RansumSubwayStation.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"


TArray<ARansumSubwayStation *> ARansumSubwayStation::AllStations;

ARansumSubwayStation::ARansumSubwayStation() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(800.0f, 800.0f, 300.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  StationName = TEXT("Subway Station");
  BaseFare = 5;
  PlatformLocation = FVector(0.0f, 0.0f, -300.0f); // Underground
}

void ARansumSubwayStation::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateSubwayStation();
  }

  // Register this station
  RegisterStation(this, this);
}

void ARansumSubwayStation::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  OpenTravelMenu(Character);
}

FText ARansumSubwayStation::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to use Subway");
}

void ARansumSubwayStation::OpenTravelMenu(ARansumCharacter *Traveler) {
  if (!Traveler) {
    return;
  }

  // TODO: Open subway travel UI showing Destinations
  UE_LOG(LogTemp, Log, TEXT("Subway: Opening travel menu at %s"), *StationName);
}

bool ARansumSubwayStation::TravelToStation(ARansumCharacter *Traveler,
                                           int32 DestinationIndex) {
  if (!Traveler || !Destinations.IsValidIndex(DestinationIndex)) {
    return false;
  }

  const FSubwayDestination &Destination = Destinations[DestinationIndex];
  ARansumPlayerState *PS = Traveler->GetPlayerState<ARansumPlayerState>();

  if (!PS) {
    return false;
  }

  // Check if can afford
  if (!PS->RemoveMoney(Destination.TravelCost)) {
    UE_LOG(LogTemp, Warning, TEXT("Subway: Cannot afford travel ($%d)"),
           Destination.TravelCost);
    return false;
  }

  // Teleport to destination
  if (Destination.DestinationStation) {
    FVector ArrivalLocation =
        Destination.DestinationStation->GetActorLocation() +
        Destination.DestinationStation->PlatformLocation;

    Traveler->SetActorLocation(ArrivalLocation);

    UE_LOG(LogTemp, Log, TEXT("Subway: Traveled to %s for $%d"),
           *Destination.StationName, Destination.TravelCost);

    return true;
  }

  return false;
}

void ARansumSubwayStation::BuyTicket(ARansumCharacter *Customer,
                                     int32 DestinationIndex) {
  if (!Customer || !Destinations.IsValidIndex(DestinationIndex)) {
    return;
  }

  // For now, just travel immediately
  // In a full implementation, you'd give the player a ticket item
  TravelToStation(Customer, DestinationIndex);
}

void ARansumSubwayStation::RegisterStation(UObject *WorldContextObject,
                                           ARansumSubwayStation *Station) {
  if (Station && !AllStations.Contains(Station)) {
    AllStations.Add(Station);
    UE_LOG(LogTemp, Log, TEXT("Subway: Registered station '%s'"),
           *Station->StationName);
  }
}

TArray<ARansumSubwayStation *>
ARansumSubwayStation::GetAllStations(UObject *WorldContextObject) {
  // Clean up invalid stations
  AllStations.RemoveAll(
      [](ARansumSubwayStation *Station) { return !IsValid(Station); });

  return AllStations;
}
