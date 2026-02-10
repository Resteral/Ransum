#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumBuildingData.generated.h"

/**
 * Building Size Categories
 */
UENUM(BlueprintType)
enum class ERansumBuildingSize : uint8 {
  Small UMETA(DisplayName = "Small"),
  Medium UMETA(DisplayName = "Medium"),
  Large UMETA(DisplayName = "Large"),
  Landmark UMETA(DisplayName = "Landmark")
};

/**
 * Interior Layout Configuration
 */
USTRUCT(BlueprintType)
struct FRansumInteriorLayout {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
  int32 RoomCount = 1;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
  int32 FloorCount = 1;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
  bool bHasHallways = false;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
  TArray<FVector> DoorLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior")
  TArray<TSubclassOf<AActor>> FurnitureTypes;
};

/**
 * Data Asset defining building archetypes for procedural placement
 */
UCLASS(BlueprintType)
class RANSUM_API URansumBuildingData : public UPrimaryDataAsset {
  GENERATED_BODY()

public:
  URansumBuildingData();

  // Building identification
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
  FText BuildingName;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
  ERansumBuildingSize SizeCategory;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Building")
  ERansumDistrictType PreferredDistrict;

  // Meshes
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meshes")
  UStaticMesh *ExteriorMesh;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meshes")
  UStaticMesh *InteriorMesh;

  // Dimensions (for collision detection during placement)
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dimensions")
  FVector BuildingExtent = FVector(1000.0f, 1000.0f, 500.0f);

  // Spawn probability per district (0.0 - 1.0)
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
  TMap<ERansumDistrictType, float> SpawnWeights;

  // Interior configuration
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interior")
  bool bHasInterior = false;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Interior",
            meta = (EditCondition = "bHasInterior"))
  FRansumInteriorLayout InteriorLayout;

  // Entry/exit points (relative to building origin)
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Access")
  TArray<FVector> EntryPoints;

  // Prop placement rules
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Props")
  TArray<TSubclassOf<AActor>> ExteriorProps;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Props")
  float PropDensity = 0.3f;

  // Can this building be a property?
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
  bool bCanBeProperty = true;

  // Get spawn weight for a specific district
  UFUNCTION(BlueprintCallable, Category = "Building")
  float GetSpawnWeightForDistrict(ERansumDistrictType District) const;
};
