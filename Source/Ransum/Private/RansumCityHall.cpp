#include "RansumCityHall.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"
#include "RansumProperty.h"

ARansumCityHall::ARansumCityHall() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(1000.0f, 1000.0f, 500.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  PropertyRegistrationFee = 100;
  PropertyTaxRate = 50;
}

void ARansumCityHall::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateCityHall();
  }
}

void ARansumCityHall::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  OpenGovernmentServices(Character);
}

FText ARansumCityHall::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to enter City Hall");
}

void ARansumCityHall::RegisterProperty(ARansumCharacter *PropertyOwner,
                                       ARansumProperty *Property) {
  if (!PropertyOwner || !Property) {
    return;
  }

  ARansumPlayerState *PS = PropertyOwner->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  if (PS->RemoveMoney(PropertyRegistrationFee)) {
    // Register property to player
    Property->SetOwner(PropertyOwner);
    UE_LOG(LogTemp, Log, TEXT("City Hall: Registered property for $%d"),
           PropertyRegistrationFee);
  } else {
    UE_LOG(LogTemp, Warning, TEXT("City Hall: Cannot afford registration fee"));
  }
}

void ARansumCityHall::PayPropertyTax(ARansumCharacter *PropertyOwner) {
  if (!PropertyOwner) {
    return;
  }

  ARansumPlayerState *PS = PropertyOwner->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  // Calculate tax based on number of properties owned
  // TODO: Get actual property count from player state
  int32 PropertyCount = 1; // Placeholder
  int32 TotalTax = PropertyTaxRate * PropertyCount;

  if (PS->RemoveMoney(TotalTax)) {
    UE_LOG(LogTemp, Log, TEXT("City Hall: Paid property tax of $%d"), TotalTax);
  } else {
    UE_LOG(LogTemp, Warning, TEXT("City Hall: Cannot afford property tax"));
  }
}

void ARansumCityHall::ViewPropertyRecords(ARansumCharacter *Citizen) {
  if (!Citizen) {
    return;
  }

  // TODO: Show UI with property records
  UE_LOG(LogTemp, Log, TEXT("City Hall: Viewing property records"));
}

void ARansumCityHall::OpenGovernmentServices(ARansumCharacter *Citizen) {
  if (!Citizen) {
    return;
  }

  // TODO: Open city hall menu UI
  UE_LOG(LogTemp, Log, TEXT("City Hall: Opening government services menu"));
}
