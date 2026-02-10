#include "RansumHospital.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"


ARansumHospital::ARansumHospital() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(1000.0f, 1000.0f, 400.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  HealingCost = 100.0f;
  HealAmount = 100.0f;
  RespawnPoint = FVector(0.0f, 0.0f, 100.0f);
}

void ARansumHospital::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateHospital();
  }
}

void ARansumHospital::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  // Check if player needs healing
  if (Character->Health < Character->MaxHealth) {
    HealPatient(Character);
  } else {
    // Open pharmacy
    OpenPharmacy(Character);
  }
}

FText ARansumHospital::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E for medical services");
}

void ARansumHospital::HealPatient(ARansumCharacter *Patient) {
  if (!Patient) {
    return;
  }

  ARansumPlayerState *PS = Patient->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  if (PS->RemoveMoney(static_cast<int32>(HealingCost))) {
    Patient->Health =
        FMath::Min(Patient->Health + HealAmount, Patient->MaxHealth);
    UE_LOG(LogTemp, Log, TEXT("Hospital: Healed %s for $%.2f"),
           *Patient->GetName(), HealingCost);
  } else {
    UE_LOG(LogTemp, Warning, TEXT("Hospital: Patient cannot afford healing"));
  }
}

bool ARansumHospital::CanAffordHealing(ARansumCharacter *Patient) const {
  if (!Patient) {
    return false;
  }

  ARansumPlayerState *PS = Patient->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return false;
  }

  return PS->GetMoney() >= static_cast<int32>(HealingCost);
}

void ARansumHospital::OpenPharmacy(ARansumCharacter *Customer) {
  if (!Customer) {
    return;
  }

  // TODO: Open pharmacy UI widget showing PharmacyInventory
  UE_LOG(LogTemp, Log, TEXT("Hospital: Opening pharmacy for %s"),
         *Customer->GetName());
}

ARansumHospital *
ARansumHospital::GetNearestHospital(UObject *WorldContextObject,
                                    FVector Location) {
  TArray<AActor *> FoundHospitals;
  UGameplayStatics::GetAllActorsOfClass(
      WorldContextObject, ARansumHospital::StaticClass(), FoundHospitals);

  ARansumHospital *NearestHospital = nullptr;
  float MinDistance = FLT_MAX;

  for (AActor *Actor : FoundHospitals) {
    ARansumHospital *Hospital = Cast<ARansumHospital>(Actor);
    if (Hospital) {
      float Distance = FVector::Dist(Location, Hospital->GetActorLocation());
      if (Distance < MinDistance) {
        MinDistance = Distance;
        NearestHospital = Hospital;
      }
    }
  }

  return NearestHospital;
}

void ARansumHospital::RespawnPlayer(ARansumCharacter *Player) {
  if (!Player) {
    return;
  }

  // Teleport to respawn point
  FVector SpawnLocation = GetActorLocation() + RespawnPoint;
  Player->SetActorLocation(SpawnLocation);

  // Restore health
  Player->Health = Player->MaxHealth;

  UE_LOG(LogTemp, Log, TEXT("Hospital: Respawned %s"), *Player->GetName());
}
