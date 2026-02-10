#include "RansumCop.h"
#include "AIController.h"
#include "Engine/DamageEvents.h" // For FDamageEvent
#include "GameFramework/CharacterMovementComponent.h"
#include "InventoryComponent.h"
#include "Kismet/GameplayStatics.h" // For UGameplayStatics
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "RansumPoliceStation.h"
#include "RansumRaiderAIController.h"


ARansumCop::ARansumCop() {
  PrimaryActorTick.bCanEverTick = true;

  PerceptionComp =
      CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
  SightConfig =
      CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

  if (PerceptionComp && SightConfig) {
    SightConfig->SightRadius = 1500.0f;
    SightConfig->LoseSightRadius = 2000.0f;
    SightConfig->PeripheralVisionAngleDegrees = 60.0f;
    SightConfig->DetectionByAffiliation.bDetectEnemies = true;
    SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
    SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

    PerceptionComp->ConfigureSense(*SightConfig);
    PerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
  }

  GetCharacterMovement()->MaxWalkSpeed = 400.0f;

  // AI defaults
  MaxHealth = 50.0f;
  Health = MaxHealth;

  // Use our custom AI Controller
  AIControllerClass = ARansumRaiderAIController::StaticClass();
  AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
}

void ARansumCop::BeginPlay() {
  Super::BeginPlay();

  if (HasAuthority() && PerceptionComp) {
    PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(
        this, &ARansumCop::OnTargetPerceived);
  }
}

void ARansumCop::OnTargetPerceived(AActor *Actor, FAIStimulus Stimulus) {
  if (!HasAuthority() || !Stimulus.WasSuccessfullySensed())
    return;

  if (!HasAuthority() || !Stimulus.WasSuccessfullySensed())
    return;

  bool bIsHostile = false;

  // Is it a Player?
  if (ARansumCharacter *Player = Cast<ARansumCharacter>(Actor)) {
    bIsHostile = true; // Always hostile during raid or if wanted
  }
  // Is it a Turret?
  else if (Actor->GetName().Contains(
               "Turret")) // Simple check, or Cast to ARansumTurret if included
  {
    bIsHostile = true;
  }

  if (bIsHostile) {
    if (ARansumRaiderAIController *AIC =
            Cast<ARansumRaiderAIController>(GetController())) {
      AIC->SetTargetActor(Actor);
    }
  }
}

void ARansumCop::TryArrest(ARansumCharacter *Player) {
  if (!Player)
    return;

  // 1. Drop what they are carrying
  Player->DropObject();

  // 2. Clear Wanted Level
  if (ARansumPlayerState *PS = Player->GetPlayerState<ARansumPlayerState>()) {
    PS->SetWantedLevel(0);

    if (UInventoryComponent *Inv =
            Player->FindComponentByClass<UInventoryComponent>()) {
      Inv->RemoveIllegalItems();
    }

    Player->Destroy(); // Valid simple "Arrest"
    UE_LOG(LogTemp, Warning, TEXT("Arrested %s!"), *Player->GetName());
  }
}

void ARansumCop::SetRaidTarget(AActor *Target) {
  RaidTarget = Target;
  if (ARansumRaiderAIController *AIC =
          Cast<ARansumRaiderAIController>(GetController())) {
    AIC->SetTargetActor(Target);
  }
}

void ARansumCop::Tick(float DeltaSeconds) {
  Super::Tick(DeltaSeconds);
  // Logic moved to Behavior Tree
}

void ARansumCop::TryAttack(AActor *Target) {
  if (!Target)
    return;

  // Visuals
  StartRedLight();

  // Damage Logic
  // If Player
  if (ARansumCharacter *Char = Cast<ARansumCharacter>(Target)) {
    FDamageEvent DamageEvent;
    Char->TakeDamage(10.0f, DamageEvent, GetController(), this);
  } else {
    // Generic Damage (works for Turrets, Properties, etc.)
    UGameplayStatics::ApplyDamage(Target, 10.0f, GetController(), this,
                                  UDamageType::StaticClass());
  }
}
