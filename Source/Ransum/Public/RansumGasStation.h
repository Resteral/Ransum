#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumGasStation.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Functional Gas Station with vehicle refueling and convenience store
 */
UCLASS()
class RANSUM_API ARansumGasStation : public AActor,
                                     public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumGasStation();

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

  // Fuel pumps
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gas Station")
  TArray<FVector> FuelPumpLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gas Station")
  float FuelPrice = 3.5f; // Price per unit

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gas Station")
  float RefuelRate = 10.0f; // Units per second

  // Store inventory
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gas Station|Store")
  TArray<class URansumItemData *> StoreInventory;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Refueling
  UFUNCTION(BlueprintCallable, Category = "Gas Station")
  void StartRefueling(class ARansumVehicle *Vehicle);

  UFUNCTION(BlueprintCallable, Category = "Gas Station")
  void StopRefueling();

  UFUNCTION(BlueprintCallable, Category = "Gas Station")
  bool CanRefuel(class ARansumVehicle *Vehicle) const;

  // Store
  UFUNCTION(BlueprintCallable, Category = "Gas Station")
  void OpenStore(class ARansumCharacter *Customer);

protected:
  UPROPERTY()
  class ARansumVehicle *CurrentRefuelingVehicle;

  UPROPERTY()
  FTimerHandle RefuelTimerHandle;

  void RefuelTick();
};
