#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RansumBuildingData.h"
#include "RansumDistrictData.h"
#include "RansumMapGenerator.generated.h"

/**
 * District Information for Voronoi-based generation
 */
USTRUCT(BlueprintType)
struct FRansumDistrictInfo {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "District")
  ERansumDistrictType DistrictType = ERansumDistrictType::Urban;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "District")
  FVector CenterLocation = FVector::ZeroVector;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "District")
  float Radius = 0.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "District")
  URansumDistrictData *DistrictData = nullptr;

  UPROPERTY(BlueprintReadWrite, Category = "District")
  TArray<AActor *> SpawnedBuildings;
};

/**
 * Procedural Map Generator for Ransum
 * Generates district-based city with buildings, roads, and landmarks
 */
UCLASS()
class RANSUM_API ARansumMapGenerator : public AActor {
  GENERATED_BODY()

public:
  ARansumMapGenerator();

protected:
  virtual void BeginPlay() override;

public:
  // --- Configuration ---
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Config")
  FVector2D MapSize = FVector2D(20000.0f, 20000.0f); // cm

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Config")
  int32 RandomSeed = 12345;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Config")
  int32 DistrictCount = 5;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Config")
  float BlockSize = 2000.0f; // Size of city blocks in cm

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Config")
  bool bGenerateOnBeginPlay = true;

  // --- Data Assets ---
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Data")
  TArray<URansumDistrictData *> DistrictDataAssets;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Generation|Data")
  TArray<URansumBuildingData *> BuildingDataAssets;

  // --- Generated Districts ---
  UPROPERTY(BlueprintReadOnly, Category = "Generation|Runtime")
  TArray<FRansumDistrictInfo> GeneratedDistricts;

  UPROPERTY(BlueprintReadOnly, Category = "Generation|Runtime")
  TArray<AActor *> AllSpawnedActors;

  // --- Generation Functions ---
  UFUNCTION(BlueprintCallable, Category = "Generation")
  void GenerateMap();

  UFUNCTION(BlueprintCallable, Category = "Generation")
  void ClearMap();

  UFUNCTION(BlueprintCallable, Category = "Generation")
  void RegenerateMap();

protected:
  // District generation
  void GenerateDistricts();
  ERansumDistrictType GetDistrictTypeAtLocation(const FVector &Location) const;
  URansumDistrictData *GetDistrictDataForType(ERansumDistrictType Type) const;

  // Building placement
  void PlaceBuildingsInDistricts();
  void PlaceBuildingsInDistrict(FRansumDistrictInfo &District);
  bool CanPlaceBuildingAt(const FVector &Location, const FVector &Extent) const;
  URansumBuildingData *
  SelectBuildingForDistrict(ERansumDistrictType DistrictType) const;

  // Road generation
  void GenerateRoads();
  void GenerateRoadNetwork(const FRansumDistrictInfo &District);

  // Landmark placement
  void PlaceLandmarkBuildings();
  void SpawnGasStations();
  void SpawnPoliceStation();
  void SpawnCityHall();
  void SpawnBank();
  void SpawnHospital();
  void SpawnSubwayStations();
  void SpawnCasino();
  void SpawnCarDealership();

  // Game element placement
  void PlaceGameElements();
  void SpawnPropertiesInDistrict(const FRansumDistrictInfo &District);
  void SpawnPlantsInDistrict(const FRansumDistrictInfo &District);
  void SpawnContainersInDistrict(const FRansumDistrictInfo &District);

  // Utility
  FRandomStream RandomStream;
  float GetPerlinNoise(float X, float Y) const;
  FVector
  GetRandomLocationInDistrict(const FRansumDistrictInfo &District) const;

  // Spatial hashing for collision detection
  TMap<FIntPoint, TArray<FBox>> SpatialGrid;
  void AddToSpatialGrid(const FVector &Location, const FVector &Extent);
  bool CheckSpatialGridCollision(const FVector &Location,
                                 const FVector &Extent) const;
  FIntPoint GetGridCell(const FVector &Location) const;
};
