#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumCarDealership.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Vehicle Data for Dealership
 */
USTRUCT(BlueprintType)
struct FDealershipVehicle {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
  TSubclassOf<class ARansumVehicle> VehicleClass;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
  FString VehicleName;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
  int32 Price = 0;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vehicle")
  UStaticMesh *DisplayMesh = nullptr;
};

/**
 * Car Dealership with vehicle purchase system
 */
UCLASS()
class RANSUM_API ARansumCarDealership : public AActor,
                                        public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumCarDealership();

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

  // Inventory
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dealership")
  TArray<FDealershipVehicle> AvailableVehicles;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dealership")
  TArray<FVector> ShowroomDisplayLocations;

  // Test Drive
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dealership")
  FVector TestDriveSpawnPoint;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dealership")
  float TestDriveDuration = 60.0f; // Seconds

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Purchase Functions
  UFUNCTION(BlueprintCallable, Category = "Dealership")
  void BrowseVehicles(class ARansumCharacter *Customer);

  UFUNCTION(BlueprintCallable, Category = "Dealership")
  bool PurchaseVehicle(class ARansumCharacter *Buyer, int32 VehicleIndex);

  UFUNCTION(BlueprintCallable, Category = "Dealership")
  void StartTestDrive(class ARansumCharacter *Driver, int32 VehicleIndex);

  UFUNCTION(BlueprintCallable, Category = "Dealership")
  void EndTestDrive(class ARansumCharacter *Driver);

protected:
  void SpawnShowroomVehicles();

  UPROPERTY()
  TMap<class ARansumCharacter *, class ARansumVehicle *> ActiveTestDrives;
};
