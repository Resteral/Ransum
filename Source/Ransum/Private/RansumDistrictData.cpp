#include "RansumDistrictData.h"

URansumDistrictData::URansumDistrictData() {
  DistrictType = ERansumDistrictType::Urban;
  DistrictName = FText::FromString("Urban District");
  Description = FText::FromString(
      "Dense city blocks with tall buildings and narrow streets.");

  MinBuildingDensity = 0.6f;
  MaxBuildingDensity = 0.9f;

  PrimaryRoadType = ERansumRoadType::Street;
  RoadWidth = 600.0f;

  VegetationDensity = 0.1f;

  DistrictColor = FLinearColor(0.5f, 0.5f, 0.5f, 1.0f); // Gray for urban
  AmbientLightIntensity = 0.8f;

  PropertySpawnChance = 0.3f;
  PlantSpawnChance = 0.05f;
  ContainerSpawnChance = 0.2f;
}
