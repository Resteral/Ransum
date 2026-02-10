#include "RansumCasino.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"


ARansumCasino::ARansumCasino() {
  PrimaryActorTick.bCanEverTick = false;

  // Create components
  BuildingMesh =
      CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
  RootComponent = BuildingMesh;

  InteractionVolume =
      CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
  InteractionVolume->SetupAttachment(RootComponent);
  InteractionVolume->SetBoxExtent(FVector(1500.0f, 1500.0f, 500.0f));

  InteriorGenerator = CreateDefaultSubobject<URansumInteriorGenerator>(
      TEXT("InteriorGenerator"));

  // Default values
  MinBet = 10;
  MaxBet = 1000;
  HouseEdge = 0.05f;
}

void ARansumCasino::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateCasino();
  }
}

void ARansumCasino::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  // TODO: Open casino menu UI
  UE_LOG(LogTemp, Log, TEXT("Casino: Player entered casino"));
}

FText ARansumCasino::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to enter Casino");
}

void ARansumCasino::PlaySlots(ARansumCharacter *Player, int32 BetAmount) {
  if (!Player || BetAmount < MinBet || BetAmount > MaxBet) {
    return;
  }

  ARansumPlayerState *PS = Player->GetPlayerState<ARansumPlayerState>();
  if (!PS || !PS->RemoveMoney(BetAmount)) {
    UE_LOG(LogTemp, Warning, TEXT("Casino: Insufficient funds for bet"));
    return;
  }

  // Simple slot machine logic
  float WinChance = 0.45f; // 45% win chance (house edge)
  float RandomValue = FMath::FRand();

  if (RandomValue < WinChance) {
    // Win!
    int32 Payout = CalculatePayout(BetAmount, WinChance);
    PS->AddMoney(Payout);
    UE_LOG(LogTemp, Log, TEXT("Casino: Player won $%d on slots!"), Payout);
  } else {
    // Lose
    UE_LOG(LogTemp, Log, TEXT("Casino: Player lost $%d on slots"), BetAmount);
  }
}

void ARansumCasino::PlayPoker(ARansumCharacter *Player, int32 BetAmount) {
  if (!Player || BetAmount < MinBet || BetAmount > MaxBet) {
    return;
  }

  ARansumPlayerState *PS = Player->GetPlayerState<ARansumPlayerState>();
  if (!PS || !PS->RemoveMoney(BetAmount)) {
    return;
  }

  // Simplified poker logic
  float WinChance = 0.48f;
  float RandomValue = FMath::FRand();

  if (RandomValue < WinChance) {
    int32 Payout = CalculatePayout(BetAmount, WinChance);
    PS->AddMoney(Payout);
    UE_LOG(LogTemp, Log, TEXT("Casino: Player won $%d at poker!"), Payout);
  } else {
    UE_LOG(LogTemp, Log, TEXT("Casino: Player lost $%d at poker"), BetAmount);
  }
}

void ARansumCasino::PlayBlackjack(ARansumCharacter *Player, int32 BetAmount) {
  if (!Player || BetAmount < MinBet || BetAmount > MaxBet) {
    return;
  }

  ARansumPlayerState *PS = Player->GetPlayerState<ARansumPlayerState>();
  if (!PS || !PS->RemoveMoney(BetAmount)) {
    return;
  }

  // Simplified blackjack logic
  float WinChance = 0.49f; // Blackjack has best odds
  float RandomValue = FMath::FRand();

  if (RandomValue < WinChance) {
    int32 Payout = CalculatePayout(BetAmount, WinChance);
    PS->AddMoney(Payout);
    UE_LOG(LogTemp, Log, TEXT("Casino: Player won $%d at blackjack!"), Payout);
  } else {
    UE_LOG(LogTemp, Log, TEXT("Casino: Player lost $%d at blackjack"),
           BetAmount);
  }
}

void ARansumCasino::ExchangeChips(ARansumCharacter *Player, int32 Amount,
                                  bool bBuyChips) {
  if (!Player || Amount <= 0) {
    return;
  }

  ARansumPlayerState *PS = Player->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  if (bBuyChips) {
    // Buy chips with cash
    if (PS->RemoveMoney(Amount)) {
      // TODO: Add chips to player inventory
      UE_LOG(LogTemp, Log, TEXT("Casino: Player bought $%d in chips"), Amount);
    }
  } else {
    // Cash out chips
    PS->AddMoney(Amount);
    UE_LOG(LogTemp, Log, TEXT("Casino: Player cashed out $%d in chips"),
           Amount);
  }
}

int32 ARansumCasino::CalculatePayout(int32 BetAmount, float WinChance) const {
  // Calculate fair payout based on odds, then apply house edge
  float FairPayout = BetAmount / WinChance;
  float ActualPayout = FairPayout * (1.0f - HouseEdge);
  return FMath::RoundToInt(ActualPayout);
}
