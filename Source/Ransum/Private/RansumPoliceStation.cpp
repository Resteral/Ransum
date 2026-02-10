#include "RansumPoliceStation.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"
#include "TimerManager.h"


ARansumPoliceStation *ARansumPoliceStation::Instance = nullptr;

ARansumPoliceStation::ARansumPoliceStation() {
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
  JailTime = 60.0f;
  BailAmount = 500;
  ArrestSpawnPoint = FVector(0.0f, 0.0f, 100.0f);
}

void ARansumPoliceStation::BeginPlay() {
  Super::BeginPlay();

  // Set as singleton instance
  Instance = this;

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GeneratePoliceStation();
  }

  UE_LOG(LogTemp, Log, TEXT("Police Station: Initialized at %s"),
         *GetActorLocation().ToString());
}

void ARansumPoliceStation::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  // Check if player is jailed
  if (JailedPlayers.Contains(Character)) {
    // Offer bail option
    UE_LOG(LogTemp, Log, TEXT("Police Station: Player can pay bail"));
    // TODO: Show bail UI
  } else {
    // Normal interaction - enter building
    UE_LOG(LogTemp, Log, TEXT("Police Station: Player entered building"));
  }
}

FText ARansumPoliceStation::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to enter Police Station");
}

void ARansumPoliceStation::ProcessArrest(ARansumCharacter *Arrestee) {
  if (!Arrestee) {
    return;
  }

  UE_LOG(LogTemp, Log, TEXT("Police Station: Processing arrest for %s"),
         *Arrestee->GetName());

  // Teleport to jail cell
  FVector JailLocation = ArrestSpawnPoint;
  if (JailCellLocations.Num() > 0) {
    int32 CellIndex = FMath::RandRange(0, JailCellLocations.Num() - 1);
    JailLocation = GetActorLocation() + JailCellLocations[CellIndex];
  }

  Arrestee->SetActorLocation(JailLocation);

  // Clear wanted level
  if (ARansumPlayerState *PS = Arrestee->GetPlayerState<ARansumPlayerState>()) {
    PS->SetWantedLevel(0);
  }

  // Start jail timer
  FTimerHandle JailTimer;
  FTimerDelegate TimerDelegate;
  TimerDelegate.BindUFunction(this, FName("OnJailTimeExpired"), Arrestee);

  GetWorld()->GetTimerManager().SetTimer(JailTimer, TimerDelegate, JailTime,
                                         false);

  JailedPlayers.Add(Arrestee, JailTimer);

  UE_LOG(LogTemp, Log, TEXT("Police Station: Player jailed for %.1f seconds"),
         JailTime);
}

void ARansumPoliceStation::ReleaseFromJail(ARansumCharacter *Prisoner) {
  if (!Prisoner || !JailedPlayers.Contains(Prisoner)) {
    return;
  }

  // Clear timer
  FTimerHandle *Timer = JailedPlayers.Find(Prisoner);
  if (Timer && Timer->IsValid()) {
    GetWorld()->GetTimerManager().ClearTimer(*Timer);
  }

  JailedPlayers.Remove(Prisoner);

  // Teleport outside
  FVector ExitLocation = GetActorLocation() + FVector(500.0f, 0.0f, 0.0f);
  Prisoner->SetActorLocation(ExitLocation);

  UE_LOG(LogTemp, Log, TEXT("Police Station: Released %s from jail"),
         *Prisoner->GetName());
}

void ARansumPoliceStation::PayBail(ARansumCharacter *Prisoner) {
  if (!Prisoner || !JailedPlayers.Contains(Prisoner)) {
    return;
  }

  ARansumPlayerState *PS = Prisoner->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  if (PS->RemoveMoney(BailAmount)) {
    UE_LOG(LogTemp, Log,
           TEXT("Police Station: Bail paid ($%d), releasing prisoner"),
           BailAmount);
    ReleaseFromJail(Prisoner);
  } else {
    UE_LOG(LogTemp, Warning,
           TEXT("Police Station: Insufficient funds for bail"));
  }
}

void ARansumPoliceStation::OnJailTimeExpired(ARansumCharacter *Prisoner) {
  UE_LOG(LogTemp, Log, TEXT("Police Station: Jail time expired"));
  ReleaseFromJail(Prisoner);
}

ARansumPoliceStation *
ARansumPoliceStation::GetPoliceStation(UObject *WorldContextObject) {
  if (Instance) {
    return Instance;
  }

  // Find in world
  TArray<AActor *> FoundStations;
  UGameplayStatics::GetAllActorsOfClass(
      WorldContextObject, ARansumPoliceStation::StaticClass(), FoundStations);

  if (FoundStations.Num() > 0) {
    Instance = Cast<ARansumPoliceStation>(FoundStations[0]);
    return Instance;
  }

  return nullptr;
}
