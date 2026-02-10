#include "RansumBuildingData.h"
#include "RansumDistrictData.h"
#include "UObject/ConstructorHelpers.h"

URansumBuildingData::URansumBuildingData() {
  BuildingName = FText::FromString("Generic Building");
  SizeCategory = ERansumBuildingSize::Medium;
  PreferredDistrict = ERansumDistrictType::Urban;

  BuildingExtent = FVector(1000.0f, 1000.0f, 500.0f);

  // Default spawn weights
  SpawnWeights.Add(ERansumDistrictType::Urban, 0.5f);
  SpawnWeights.Add(ERansumDistrictType::Suburban, 0.3f);
  SpawnWeights.Add(ERansumDistrictType::Rural, 0.1f);
  SpawnWeights.Add(ERansumDistrictType::Industrial, 0.4f);
  SpawnWeights.Add(ERansumDistrictType::Commercial, 0.2f);

  bHasInterior = false;
  PropDensity = 0.3f;
  bCanBeProperty = true;

  // Default entry point at front center
  EntryPoints.Add(FVector(BuildingExtent.X, 0.0f, 0.0f));

  // Default Mesh (ChamferCube)
  static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMeshAsset(
      TEXT("/Game/LevelPrototyping/Meshes/SM_ChamferCube.SM_ChamferCube"));
  if (DefaultMeshAsset.Succeeded()) {
    ExteriorMesh = DefaultMeshAsset.Object;
  }
}

float URansumBuildingData::GetSpawnWeightForDistrict(
    ERansumDistrictType District) const {
  const float *Weight = SpawnWeights.Find(District);
  return Weight ? *Weight : 0.0f;
}
