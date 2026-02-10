#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumCasino.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Casino with gambling games and VIP rooms
 */
UCLASS()
class RANSUM_API ARansumCasino : public AActor, public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumCasino();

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

  // Gambling
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino")
  int32 MinBet = 10;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino")
  int32 MaxBet = 1000;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino")
  float HouseEdge = 0.05f; // 5% house advantage

  // Games
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino|Games")
  TArray<FVector> SlotMachineLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino|Games")
  TArray<FVector> PokerTableLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Casino|Games")
  TArray<FVector> BlackjackTableLocations;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Gambling Functions
  UFUNCTION(BlueprintCallable, Category = "Casino")
  void PlaySlots(class ARansumCharacter *Player, int32 BetAmount);

  UFUNCTION(BlueprintCallable, Category = "Casino")
  void PlayPoker(class ARansumCharacter *Player, int32 BetAmount);

  UFUNCTION(BlueprintCallable, Category = "Casino")
  void PlayBlackjack(class ARansumCharacter *Player, int32 BetAmount);

  UFUNCTION(BlueprintCallable, Category = "Casino")
  void ExchangeChips(class ARansumCharacter *Player, int32 Amount,
                     bool bBuyChips);

protected:
  int32 CalculatePayout(int32 BetAmount, float WinChance) const;
};
