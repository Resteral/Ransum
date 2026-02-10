#include "RansumBank.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumInteriorGenerator.h"
#include "RansumPlayerState.h"


ARansumBank::ARansumBank() {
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
  WithdrawalFee = 5.0f;
  bVaultLocked = true;
  VaultCash = 100000;
  MinWantedLevelForHeist = 3;
}

void ARansumBank::BeginPlay() {
  Super::BeginPlay();

  // Generate interior
  if (InteriorGenerator) {
    InteriorGenerator->GenerateBank();
  }
}

void ARansumBank::Interact_Implementation(AActor *Interactor) {
  ARansumCharacter *Character = Cast<ARansumCharacter>(Interactor);
  if (!Character) {
    return;
  }

  // Open ATM interface
  UseATM(Character);
}

FText ARansumBank::GetInteractionPrompt_Implementation() {
  return FText::FromString("Press E to use ATM");
}

void ARansumBank::UseATM(ARansumCharacter *User) {
  if (!User) {
    return;
  }

  // TODO: Open ATM UI widget
  UE_LOG(LogTemp, Log, TEXT("Bank: Opening ATM for %s"), *User->GetName());
}

bool ARansumBank::Withdraw(ARansumCharacter *User, int32 Amount) {
  if (!User || Amount <= 0) {
    return false;
  }

  ARansumPlayerState *PS = User->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return false;
  }

  int32 TotalCost = Amount + static_cast<int32>(WithdrawalFee);

  if (PS->GetMoney() >= TotalCost) {
    PS->RemoveMoney(static_cast<int32>(WithdrawalFee));
    UE_LOG(LogTemp, Log, TEXT("Bank: Withdrew $%d (fee: $%.2f)"), Amount,
           WithdrawalFee);
    return true;
  }

  return false;
}

bool ARansumBank::Deposit(ARansumCharacter *User, int32 Amount) {
  if (!User || Amount <= 0) {
    return false;
  }

  ARansumPlayerState *PS = User->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return false;
  }

  if (PS->RemoveMoney(Amount)) {
    // In a real implementation, you'd store this in a bank account
    UE_LOG(LogTemp, Log, TEXT("Bank: Deposited $%d"), Amount);
    return true;
  }

  return false;
}

void ARansumBank::AttemptHeist(ARansumCharacter *Robber) {
  if (!Robber) {
    return;
  }

  if (bVaultLocked) {
    UE_LOG(LogTemp, Warning, TEXT("Bank: Vault is locked!"));
    return;
  }

  ARansumPlayerState *PS = Robber->GetPlayerState<ARansumPlayerState>();
  if (!PS) {
    return;
  }

  // Give money from vault
  PS->AddMoney(VaultCash);
  VaultCash = 0;

  // Raise wanted level significantly
  PS->SetWantedLevel(FMath::Max(PS->WantedLevel, MinWantedLevelForHeist));

  UE_LOG(LogTemp, Warning,
         TEXT("Bank: HEIST! Player stole $%d, wanted level raised!"),
         VaultCash);
}

void ARansumBank::UnlockVault() {
  bVaultLocked = false;
  UE_LOG(LogTemp, Log, TEXT("Bank: Vault unlocked"));
}

void ARansumBank::LockVault() {
  bVaultLocked = true;
  UE_LOG(LogTemp, Log, TEXT("Bank: Vault locked"));
}
