#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumPoliceStation.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Police Station with arrest spawn point and jail cells
 */
UCLASS()
class RANSUM_API ARansumPoliceStation : public AActor,
                                        public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumPoliceStation();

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

  // Jail system
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police Station")
  TArray<FVector> JailCellLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police Station")
  FVector ArrestSpawnPoint;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police Station")
  float JailTime = 60.0f; // Seconds

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Police Station")
  int32 BailAmount = 500;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Arrest handling
  UFUNCTION(BlueprintCallable, Category = "Police Station")
  void ProcessArrest(class ARansumCharacter *Arrestee);

  UFUNCTION(BlueprintCallable, Category = "Police Station")
  void ReleaseFromJail(class ARansumCharacter *Prisoner);

  UFUNCTION(BlueprintCallable, Category = "Police Station")
  void PayBail(class ARansumCharacter *Prisoner);

  // Get the global police station instance
  UFUNCTION(BlueprintCallable, Category = "Police Station",
            meta = (WorldContext = "WorldContextObject"))
  static ARansumPoliceStation *GetPoliceStation(UObject *WorldContextObject);

protected:
  // Currently jailed players
  UPROPERTY()
  TMap<class ARansumCharacter *, FTimerHandle> JailedPlayers;

  void OnJailTimeExpired(class ARansumCharacter *Prisoner);

  // Singleton reference
  static ARansumPoliceStation *Instance;
};
