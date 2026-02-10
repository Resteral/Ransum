#include "RansumMapGenerator.h"
#include "DrawDebugHelpers.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"
#include "RansumBank.h"
#include "RansumCarDealership.h"
#include "RansumCasino.h"
#include "RansumCityHall.h"
#include "RansumGasStation.h"
#include "RansumHospital.h"
#include "RansumPoliceStation.h"
#include "RansumSubwayStation.h"

ARansumMapGenerator::ARansumMapGenerator() {
  PrimaryActorTick.bCanEverTick = false;

  MapSize = FVector2D(20000.0f, 20000.0f);
  RandomSeed = 12345;
  DistrictCount = 5;
  BlockSize = 2000.0f;
  bGenerateOnBeginPlay = true;
}

void ARansumMapGenerator::BeginPlay() {
  Super::BeginPlay();

  if (bGenerateOnBeginPlay) {
    GenerateMap();
  }
}

void ARansumMapGenerator::GenerateMap() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumMapGenerator: Starting map generation with seed %d"),
         RandomSeed);

  // Initialize random stream
  RandomStream.Initialize(RandomSeed);

  // Clear any existing map
  ClearMap();

  // Generation pipeline
  GenerateDistricts();
  PlaceBuildingsInDistricts();
  GenerateRoads();
  PlaceLandmarkBuildings();
  PlaceGameElements();

  UE_LOG(LogTemp, Log,
         TEXT("RansumMapGenerator: Map generation complete. Spawned %d actors"),
         AllSpawnedActors.Num());
}

void ARansumMapGenerator::ClearMap() {
  UE_LOG(LogTemp, Log, TEXT("RansumMapGenerator: Clearing existing map"));

  // Destroy all spawned actors
  for (AActor *Actor : AllSpawnedActors) {
    if (Actor && IsValid(Actor)) {
      Actor->Destroy();
    }
  }

  AllSpawnedActors.Empty();
  GeneratedDistricts.Empty();
  SpatialGrid.Empty();
}

void ARansumMapGenerator::RegenerateMap() {
  // Increment seed for variation
  RandomSeed++;
  GenerateMap();
}

// ============================================================================
// DISTRICT GENERATION
// ============================================================================

void ARansumMapGenerator::GenerateDistricts() {
  UE_LOG(LogTemp, Log, TEXT("RansumMapGenerator: Generating %d districts"),
         DistrictCount);

  GeneratedDistricts.Empty();

  // Generate district centers using Poisson disk sampling for even distribution
  TArray<FVector> DistrictCenters;
  float MinDistance = FMath::Sqrt(MapSize.X * MapSize.Y / DistrictCount) * 0.7f;

  for (int32 i = 0; i < DistrictCount; i++) {
    FVector Center;
    int32 Attempts = 0;
    bool bValidLocation = false;

    while (!bValidLocation && Attempts < 100) {
      Center =
          FVector(RandomStream.FRandRange(-MapSize.X / 2, MapSize.X / 2),
                  RandomStream.FRandRange(-MapSize.Y / 2, MapSize.Y / 2), 0.0f);

      bValidLocation = true;
      for (const FVector &ExistingCenter : DistrictCenters) {
        if (FVector::Dist2D(Center, ExistingCenter) < MinDistance) {
          bValidLocation = false;
          break;
        }
      }
      Attempts++;
    }

    if (bValidLocation) {
      DistrictCenters.Add(Center);
    }
  }

  // Assign district types
  TArray<ERansumDistrictType> DistrictTypes = {
      ERansumDistrictType::Urban, ERansumDistrictType::Suburban,
      ERansumDistrictType::Rural, ERansumDistrictType::Industrial,
      ERansumDistrictType::Commercial};

  for (int32 i = 0; i < DistrictCenters.Num(); i++) {
    FRansumDistrictInfo District;
    District.CenterLocation = DistrictCenters[i];
    District.DistrictType = DistrictTypes[i % DistrictTypes.Num()];
    District.Radius = MinDistance;
    District.DistrictData = GetDistrictDataForType(District.DistrictType);

    GeneratedDistricts.Add(District);

    UE_LOG(LogTemp, Log, TEXT("  District %d: Type=%d at (%f, %f)"), i,
           (int32)District.DistrictType, District.CenterLocation.X,
           District.CenterLocation.Y);
  }
}

ERansumDistrictType
ARansumMapGenerator::GetDistrictTypeAtLocation(const FVector &Location) const {
  // Find nearest district center (Voronoi cell)
  float MinDistance = FLT_MAX;
  ERansumDistrictType NearestType = ERansumDistrictType::Urban;

  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    float Distance = FVector::Dist2D(Location, District.CenterLocation);
    if (Distance < MinDistance) {
      MinDistance = Distance;
      NearestType = District.DistrictType;
    }
  }

  return NearestType;
}

URansumDistrictData *
ARansumMapGenerator::GetDistrictDataForType(ERansumDistrictType Type) const {
  for (URansumDistrictData *Data : DistrictDataAssets) {
    if (Data && Data->DistrictType == Type) {
      return Data;
    }
  }
  return nullptr;
}

// ============================================================================
// BUILDING PLACEMENT
// ============================================================================

void ARansumMapGenerator::PlaceBuildingsInDistricts() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumMapGenerator: Placing buildings in districts"));

  for (FRansumDistrictInfo &District : GeneratedDistricts) {
    PlaceBuildingsInDistrict(District);
  }
}

void ARansumMapGenerator::PlaceBuildingsInDistrict(
    FRansumDistrictInfo &District) {
  if (!District.DistrictData) {
    UE_LOG(LogTemp, Warning, TEXT("  District has no data asset, skipping"));
    return;
  }

  // Calculate number of buildings based on density
  float Density =
      RandomStream.FRandRange(District.DistrictData->MinBuildingDensity,
                              District.DistrictData->MaxBuildingDensity);
  float DistrictArea = PI * District.Radius * District.Radius;
  int32 BuildingCount =
      FMath::RoundToInt((DistrictArea / (BlockSize * BlockSize)) * Density);

  UE_LOG(LogTemp, Log,
         TEXT("  Placing %d buildings in district (density=%.2f)"),
         BuildingCount, Density);

  int32 PlacedCount = 0;
  int32 Attempts = 0;
  int32 MaxAttempts = BuildingCount * 10;

  while (PlacedCount < BuildingCount && Attempts < MaxAttempts) {
    Attempts++;

    // Get random location within district
    FVector Location = GetRandomLocationInDistrict(District);

    // Select building type
    URansumBuildingData *BuildingData =
        SelectBuildingForDistrict(District.DistrictType);
    if (!BuildingData || !BuildingData->ExteriorMesh) {
      continue;
    }

    // Check if we can place building here
    if (!CanPlaceBuildingAt(Location, BuildingData->BuildingExtent)) {
      continue;
    }

    // Spawn building
    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AStaticMeshActor *Building = GetWorld()->SpawnActor<AStaticMeshActor>(
        AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator,
        SpawnParams);

    if (Building) {
      Building->GetStaticMeshComponent()->SetStaticMesh(
          BuildingData->ExteriorMesh);
      Building->SetActorScale3D(FVector(1.0f));

      District.SpawnedBuildings.Add(Building);
      AllSpawnedActors.Add(Building);
      AddToSpatialGrid(Location, BuildingData->BuildingExtent);

      PlacedCount++;
    }
  }

  UE_LOG(LogTemp, Log, TEXT("  Placed %d/%d buildings (%d attempts)"),
         PlacedCount, BuildingCount, Attempts);
}

bool ARansumMapGenerator::CanPlaceBuildingAt(const FVector &Location,
                                             const FVector &Extent) const {
  return !CheckSpatialGridCollision(Location, Extent);
}

URansumBuildingData *ARansumMapGenerator::SelectBuildingForDistrict(
    ERansumDistrictType DistrictType) const {
  // Build weighted list
  TArray<URansumBuildingData *> ValidBuildings;
  TArray<float> Weights;

  for (URansumBuildingData *Building : BuildingDataAssets) {
    if (Building) {
      float Weight = Building->GetSpawnWeightForDistrict(DistrictType);
      if (Weight > 0.0f) {
        ValidBuildings.Add(Building);
        Weights.Add(Weight);
      }
    }
  }

  if (ValidBuildings.Num() == 0) {
    return nullptr;
  }

  // Weighted random selection
  float TotalWeight = 0.0f;
  for (float Weight : Weights) {
    TotalWeight += Weight;
  }

  float RandomValue = RandomStream.FRandRange(0.0f, TotalWeight);
  float CurrentWeight = 0.0f;

  for (int32 i = 0; i < ValidBuildings.Num(); i++) {
    CurrentWeight += Weights[i];
    if (RandomValue <= CurrentWeight) {
      return ValidBuildings[i];
    }
  }

  return ValidBuildings.Last();
}

// ============================================================================
// ROAD GENERATION
// ============================================================================

void ARansumMapGenerator::GenerateRoads() {
  UE_LOG(LogTemp, Log, TEXT("RansumMapGenerator: Generating road network"));

  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    GenerateRoadNetwork(District);
  }
}

void ARansumMapGenerator::GenerateRoadNetwork(
    const FRansumDistrictInfo &District) {
  // TODO: Implement procedural road generation using ProceduralMeshComponent
  // For now, this is a placeholder
  UE_LOG(LogTemp, Log, TEXT("  Road generation for district (placeholder)"));
}

// ============================================================================
// LANDMARK PLACEMENT
// ============================================================================

void ARansumMapGenerator::PlaceLandmarkBuildings() {
  UE_LOG(LogTemp, Log, TEXT("RansumMapGenerator: Placing landmark buildings"));

  SpawnGasStations();
  SpawnPoliceStation();
  SpawnCityHall();
  SpawnBank();
  SpawnHospital();
  SpawnSubwayStations();
  SpawnCasino();
  SpawnCarDealership();
}

void ARansumMapGenerator::SpawnGasStations() {
  // Spawn 2-3 gas stations across different districts
  int32 GasStationCount = RandomStream.RandRange(2, 3);

  for (int32 i = 0; i < GasStationCount && i < GeneratedDistricts.Num(); i++) {
    const FRansumDistrictInfo &District = GeneratedDistricts[i];
    FVector SpawnLocation = GetRandomLocationInDistrict(District);
    SpawnLocation.Z = 0.0f;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    ARansumGasStation *GasStation = GetWorld()->SpawnActor<ARansumGasStation>(
        ARansumGasStation::StaticClass(), SpawnLocation, FRotator::ZeroRotator,
        SpawnParams);

    if (GasStation) {
      AllSpawnedActors.Add(GasStation);
      UE_LOG(LogTemp, Log, TEXT("  Spawned gas station %d at %s"), i + 1,
             *SpawnLocation.ToString());
    }
  }
}

void ARansumMapGenerator::SpawnPoliceStation() {
  // Find urban district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Urban) {
      FVector SpawnLocation = District.CenterLocation;
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumPoliceStation *PoliceStation =
          GetWorld()->SpawnActor<ARansumPoliceStation>(
              ARansumPoliceStation::StaticClass(), SpawnLocation,
              FRotator::ZeroRotator, SpawnParams);

      if (PoliceStation) {
        AllSpawnedActors.Add(PoliceStation);
        UE_LOG(LogTemp, Log, TEXT("  Spawned police station at %s"),
               *SpawnLocation.ToString());
      }
      break; // Only spawn one
    }
  }
}

void ARansumMapGenerator::SpawnCityHall() {
  // Find commercial or urban district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Commercial ||
        District.DistrictType == ERansumDistrictType::Urban) {
      FVector SpawnLocation =
          District.CenterLocation + FVector(500.0f, 500.0f, 0.0f);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumCityHall *CityHall = GetWorld()->SpawnActor<ARansumCityHall>(
          ARansumCityHall::StaticClass(), SpawnLocation, FRotator::ZeroRotator,
          SpawnParams);

      if (CityHall) {
        AllSpawnedActors.Add(CityHall);
        UE_LOG(LogTemp, Log, TEXT("  Spawned city hall at %s"),
               *SpawnLocation.ToString());
      }
      break;
    }
  }
}

void ARansumMapGenerator::SpawnBank() {
  // Find commercial district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Commercial) {
      FVector SpawnLocation = GetRandomLocationInDistrict(District);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumBank *Bank = GetWorld()->SpawnActor<ARansumBank>(
          ARansumBank::StaticClass(), SpawnLocation, FRotator::ZeroRotator,
          SpawnParams);

      if (Bank) {
        AllSpawnedActors.Add(Bank);
        UE_LOG(LogTemp, Log, TEXT("  Spawned bank at %s"),
               *SpawnLocation.ToString());
      }
      break;
    }
  }
}

void ARansumMapGenerator::SpawnHospital() {
  // Find urban district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Urban) {
      FVector SpawnLocation =
          District.CenterLocation + FVector(-500.0f, 500.0f, 0.0f);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumHospital *Hospital = GetWorld()->SpawnActor<ARansumHospital>(
          ARansumHospital::StaticClass(), SpawnLocation, FRotator::ZeroRotator,
          SpawnParams);

      if (Hospital) {
        AllSpawnedActors.Add(Hospital);
        UE_LOG(LogTemp, Log, TEXT("  Spawned hospital at %s"),
               *SpawnLocation.ToString());
      }
      break;
    }
  }
}

void ARansumMapGenerator::SpawnSubwayStations() {
  // Spawn 2 subway stations in urban districts
  int32 SpawnedCount = 0;

  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Urban &&
        SpawnedCount < 2) {
      FVector SpawnLocation = GetRandomLocationInDistrict(District);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumSubwayStation *SubwayStation =
          GetWorld()->SpawnActor<ARansumSubwayStation>(
              ARansumSubwayStation::StaticClass(), SpawnLocation,
              FRotator::ZeroRotator, SpawnParams);

      if (SubwayStation) {
        SubwayStation->StationName =
            FString::Printf(TEXT("Station %d"), SpawnedCount + 1);
        AllSpawnedActors.Add(SubwayStation);
        UE_LOG(LogTemp, Log, TEXT("  Spawned subway station at %s"),
               *SpawnLocation.ToString());
        SpawnedCount++;
      }
    }
  }
}

void ARansumMapGenerator::SpawnCasino() {
  // Find commercial district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Commercial) {
      FVector SpawnLocation =
          District.CenterLocation + FVector(1000.0f, 0.0f, 0.0f);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumCasino *Casino = GetWorld()->SpawnActor<ARansumCasino>(
          ARansumCasino::StaticClass(), SpawnLocation, FRotator::ZeroRotator,
          SpawnParams);

      if (Casino) {
        AllSpawnedActors.Add(Casino);
        UE_LOG(LogTemp, Log, TEXT("  Spawned casino at %s"),
               *SpawnLocation.ToString());
      }
      break;
    }
  }
}

void ARansumMapGenerator::SpawnCarDealership() {
  // Find commercial or suburban district
  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    if (District.DistrictType == ERansumDistrictType::Commercial ||
        District.DistrictType == ERansumDistrictType::Suburban) {
      FVector SpawnLocation = GetRandomLocationInDistrict(District);
      SpawnLocation.Z = 0.0f;

      FActorSpawnParameters SpawnParams;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

      ARansumCarDealership *Dealership =
          GetWorld()->SpawnActor<ARansumCarDealership>(
              ARansumCarDealership::StaticClass(), SpawnLocation,
              FRotator::ZeroRotator, SpawnParams);

      if (Dealership) {
        AllSpawnedActors.Add(Dealership);
        UE_LOG(LogTemp, Log, TEXT("  Spawned car dealership at %s"),
               *SpawnLocation.ToString());
      }
      break;
    }
  }
}

// ============================================================================
// GAME ELEMENT PLACEMENT
// ============================================================================

void ARansumMapGenerator::PlaceGameElements() {
  UE_LOG(LogTemp, Log, TEXT("RansumMapGenerator: Placing game elements"));

  for (const FRansumDistrictInfo &District : GeneratedDistricts) {
    SpawnPropertiesInDistrict(District);
    SpawnPlantsInDistrict(District);
    SpawnContainersInDistrict(District);
  }
}

void ARansumMapGenerator::SpawnPropertiesInDistrict(
    const FRansumDistrictInfo &District) {
  // TODO: Spawn properties based on district data
  UE_LOG(LogTemp, Log, TEXT("  Spawning properties in district (placeholder)"));
}

void ARansumMapGenerator::SpawnPlantsInDistrict(
    const FRansumDistrictInfo &District) {
  // TODO: Spawn plants based on district data
  UE_LOG(LogTemp, Log, TEXT("  Spawning plants in district (placeholder)"));
}

void ARansumMapGenerator::SpawnContainersInDistrict(
    const FRansumDistrictInfo &District) {
  // TODO: Spawn loot containers based on district data
  UE_LOG(LogTemp, Log, TEXT("  Spawning containers in district (placeholder)"));
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

float ARansumMapGenerator::GetPerlinNoise(float X, float Y) const {
  // Simple Perlin noise implementation
  // In production, use FMath::PerlinNoise2D or a more sophisticated
  // implementation
  return FMath::PerlinNoise2D(FVector2D(X * 0.01f, Y * 0.01f));
}

FVector ARansumMapGenerator::GetRandomLocationInDistrict(
    const FRansumDistrictInfo &District) const {
  // Random point within district radius
  float Angle = RandomStream.FRandRange(0.0f, 2.0f * PI);
  float Distance = RandomStream.FRandRange(0.0f, District.Radius);

  FVector Offset =
      FVector(FMath::Cos(Angle) * Distance, FMath::Sin(Angle) * Distance, 0.0f);

  return District.CenterLocation + Offset;
}

// ============================================================================
// SPATIAL HASHING
// ============================================================================

void ARansumMapGenerator::AddToSpatialGrid(const FVector &Location,
                                           const FVector &Extent) {
  FIntPoint Cell = GetGridCell(Location);
  FBox BoundingBox(Location - Extent, Location + Extent);

  if (!SpatialGrid.Contains(Cell)) {
    SpatialGrid.Add(Cell, TArray<FBox>());
  }

  SpatialGrid[Cell].Add(BoundingBox);
}

bool ARansumMapGenerator::CheckSpatialGridCollision(
    const FVector &Location, const FVector &Extent) const {
  FIntPoint Cell = GetGridCell(Location);
  FBox TestBox(Location - Extent, Location + Extent);

  // Check current cell and neighbors
  for (int32 dx = -1; dx <= 1; dx++) {
    for (int32 dy = -1; dy <= 1; dy++) {
      FIntPoint CheckCell(Cell.X + dx, Cell.Y + dy);

      if (const TArray<FBox> *Boxes = SpatialGrid.Find(CheckCell)) {
        for (const FBox &Box : *Boxes) {
          if (TestBox.Intersect(Box)) {
            return true; // Collision detected
          }
        }
      }
    }
  }

  return false; // No collision
}

FIntPoint ARansumMapGenerator::GetGridCell(const FVector &Location) const {
  const float CellSize = BlockSize;
  return FIntPoint(FMath::FloorToInt(Location.X / CellSize),
                   FMath::FloorToInt(Location.Y / CellSize));
}
