#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumBank.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Bank with ATM system and vault
 */
UCLASS()
class RANSUM_API ARansumBank : public AActor, public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumBank();

protected:
  virtual void BeginPlay() override;

public:
  // Components
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  UStaticMeshComponent *BuildingMesh;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  UBoxComponent *InteractionVolume;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  URansumInteriorGenerator *InteriorGenerator;

  // ATM System
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank")
  TArray<FVector> ATMLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank")
  float WithdrawalFee = 5.0f;

  // Vault
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank|Vault")
  FVector VaultLocation;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank|Vault")
  bool bVaultLocked = true;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank|Vault")
  int32 VaultCash = 100000;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bank|Vault")
  int32 MinWantedLevelForHeist = 3;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // ATM Functions
  UFUNCTION(BlueprintCallable, Category = "Bank")
  void UseATM(class ARansumCharacter *User);

  UFUNCTION(BlueprintCallable, Category = "Bank")
  bool Withdraw(class ARansumCharacter *User, int32 Amount);

  UFUNCTION(BlueprintCallable, Category = "Bank")
  bool Deposit(class ARansumCharacter *User, int32 Amount);

  // Vault Functions
  UFUNCTION(BlueprintCallable, Category = "Bank")
  void AttemptHeist(class ARansumCharacter *Robber);

  UFUNCTION(BlueprintCallable, Category = "Bank")
  void UnlockVault();

  UFUNCTION(BlueprintCallable, Category = "Bank")
  void LockVault();
};
