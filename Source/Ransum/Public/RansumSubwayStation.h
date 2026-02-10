#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumSubwayStation.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Subway Station Destination
 */
USTRUCT(BlueprintType)
struct FSubwayDestination {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  FString StationName;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  class ARansumSubwayStation *DestinationStation = nullptr;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  int32 TravelCost = 0;
};

/**
 * Subway Station with fast travel system
 */
UCLASS()
class RANSUM_API ARansumSubwayStation : public AActor,
                                        public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumSubwayStation();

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

  // Station Info
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  FString StationName;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  TArray<FSubwayDestination> Destinations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  FVector PlatformLocation;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Subway")
  int32 BaseFare = 5;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Travel Functions
  UFUNCTION(BlueprintCallable, Category = "Subway")
  void OpenTravelMenu(class ARansumCharacter *Traveler);

  UFUNCTION(BlueprintCallable, Category = "Subway")
  bool TravelToStation(class ARansumCharacter *Traveler,
                       int32 DestinationIndex);

  UFUNCTION(BlueprintCallable, Category = "Subway")
  void BuyTicket(class ARansumCharacter *Customer, int32 DestinationIndex);

  // Network
  UFUNCTION(BlueprintCallable, Category = "Subway",
            meta = (WorldContext = "WorldContextObject"))
  static void RegisterStation(UObject *WorldContextObject,
                              ARansumSubwayStation *Station);

  UFUNCTION(BlueprintCallable, Category = "Subway",
            meta = (WorldContext = "WorldContextObject"))
  static TArray<ARansumSubwayStation *>
  GetAllStations(UObject *WorldContextObject);

protected:
  static TArray<ARansumSubwayStation *> AllStations;
};
