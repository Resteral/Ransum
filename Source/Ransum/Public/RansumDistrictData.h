#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumDistrictData.generated.h"

/**
 * District Types for Procedural Map Generation
 */
UENUM(BlueprintType)
enum class ERansumDistrictType : uint8
{
	Urban UMETA(DisplayName = "Urban District"),
	Suburban UMETA(DisplayName = "Suburban District"),
	Rural UMETA(DisplayName = "Rural District"),
	Industrial UMETA(DisplayName = "Industrial District"),
	Commercial UMETA(DisplayName = "Commercial Hub")
};

/**
 * Road Types for Different Districts
 */
UENUM(BlueprintType)
enum class ERansumRoadType : uint8
{
	Highway UMETA(DisplayName = "Highway"),
	Street UMETA(DisplayName = "Street"),
	Road UMETA(DisplayName = "Road"),
	DirtRoad UMETA(DisplayName = "Dirt Road"),
	Alley UMETA(DisplayName = "Alley")
};

/**
 * Data Asset defining characteristics for each district type
 */
UCLASS(BlueprintType)
class RANSUM_API URansumDistrictData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URansumDistrictData();

	// District identification
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "District")
	ERansumDistrictType DistrictType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "District")
	FText DistrictName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "District", meta = (MultiLine = true))
	FText Description;

	// Building density (0.0 = no buildings, 1.0 = maximum density)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MinBuildingDensity = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Generation", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MaxBuildingDensity = 0.7f;

	// Road specifications
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Roads")
	ERansumRoadType PrimaryRoadType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Roads")
	float RoadWidth = 800.0f; // cm

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Roads")
	UMaterialInterface* RoadMaterial;

	// Building archetypes allowed in this district
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Buildings")
	TArray<TSubclassOf<AActor>> AllowedBuildingClasses;

	// Vegetation and props
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Environment")
	float VegetationDensity = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Environment")
	TArray<TSubclassOf<AActor>> VegetationTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Environment")
	TArray<TSubclassOf<AActor>> PropTypes;

	// Visual theming
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals")
	FLinearColor DistrictColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visuals")
	float AmbientLightIntensity = 1.0f;

	// Game element spawn rules
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
	float PropertySpawnChance = 0.2f; // 20% of buildings can be properties

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
	float PlantSpawnChance = 0.3f; // 30% chance for plant spawns

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay")
	float ContainerSpawnChance = 0.15f; // 15% chance for loot containers
};
