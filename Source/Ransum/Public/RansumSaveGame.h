#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RansumItemData.h"
#include "RansumSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FInventoryEntrySaveData {
  GENERATED_BODY()

  UPROPERTY()
  FString ItemAssetPath;

  UPROPERTY()
  int32 Quantity = 0;
};

USTRUCT(BlueprintType)
struct FSkillSaveData {
  GENERATED_BODY()

  UPROPERTY()
  int32 XP = 0;

  UPROPERTY()
  int32 Level = 1;

  UPROPERTY()
  int32 SkillPoints = 0;

  UPROPERTY()
  TMap<FString, int32> UnlockedSkills; // AssetPath -> Level
};

USTRUCT(BlueprintType)
struct FActiveQuestSaveData {
  GENERATED_BODY()

  UPROPERTY()
  FString QuestObjPath;

  UPROPERTY()
  TArray<int32> Progress;
};

USTRUCT(BlueprintType)
struct FQuestSaveData {
  GENERATED_BODY()

  UPROPERTY()
  TArray<FActiveQuestSaveData> ActiveQuests;

  UPROPERTY()
  TArray<FString> CompletedQuests; // Asset Paths
};

USTRUCT(BlueprintType)
struct FPlayerSaveData {
  GENERATED_BODY()

  UPROPERTY()
  int32 Money = 0;

  UPROPERTY()
  TArray<FInventoryEntrySaveData> Inventory;

  UPROPERTY()
  FSkillSaveData Skills;

  UPROPERTY()
  FQuestSaveData Quests;

  // Future: Reputation, Job, etc.
};

USTRUCT(BlueprintType)
struct FFurnitureSaveData {
  GENERATED_BODY()

  UPROPERTY()
  TSubclassOf<AActor> ClassToSpawn;

  UPROPERTY()
  FTransform Transform;

  UPROPERTY()
  float Health = 0.0f;

  UPROPERTY()
  FString OwnerPlayerName; // To restore ownership
};

USTRUCT(BlueprintType)
struct FPropertySaveData {
  GENERATED_BODY()

  UPROPERTY()
  FString PropertyName; // Use Name or Location ID to map back to level actor

  UPROPERTY()
  FVector Location = FVector::ZeroVector;

  UPROPERTY()
  FString OwnerName;

  UPROPERTY()
  float Health = 0.0f;

  UPROPERTY()
  float Heat = 0.0f;
};

/**
 * Persists World State and Player Progress.
 */
UCLASS()
class RANSUM_API URansumSaveGame : public USaveGame {
  GENERATED_BODY()

public:
  UPROPERTY()
  TArray<FSkillSaveData> Skills;

  UPROPERTY()
  TArray<FQuestSaveData> Quests;

  UPROPERTY()
  TArray<FFurnitureSaveData> PlacedFurniture;

  UPROPERTY()
  TArray<FPropertySaveData> SavedProperties;

  UPROPERTY()
  TMap<FString, FPlayerSaveData> SavedPlayers;
};
