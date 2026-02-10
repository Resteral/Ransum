#pragma once

#include "Components/ActorComponent.h"
#include "CoreMinimal.h"
#include "RansumInteriorGenerator.generated.h"

/**
 * Interior Room Type
 */
UENUM(BlueprintType)
enum class ERansumRoomType : uint8 {
  Generic UMETA(DisplayName = "Generic Room"),
  Store UMETA(DisplayName = "Store"),
  Office UMETA(DisplayName = "Office"),
  Hallway UMETA(DisplayName = "Hallway"),
  Bathroom UMETA(DisplayName = "Bathroom"),
  Kitchen UMETA(DisplayName = "Kitchen"),
  // Mall-specific
  FoodCourt UMETA(DisplayName = "Food Court"),
  AnchorStore UMETA(DisplayName = "Anchor Store"),
  Kiosk UMETA(DisplayName = "Kiosk"),
  // Landmark-specific
  JailCell UMETA(DisplayName = "Jail Cell"),
  VaultRoom UMETA(DisplayName = "Vault"),
  EmergencyRoom UMETA(DisplayName = "Emergency Room"),
  CasinoFloor UMETA(DisplayName = "Casino Floor"),
  Showroom UMETA(DisplayName = "Showroom")
};

/**
 * Room Definition
 */
USTRUCT(BlueprintType)
struct FRansumRoom {
  GENERATED_BODY()

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
  ERansumRoomType RoomType = ERansumRoomType::Generic;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
  FBox Bounds;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
  TArray<FVector> DoorLocations;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Room")
  TArray<AActor *> SpawnedProps;
};

/**
 * Component for generating procedural building interiors
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RANSUM_API URansumInteriorGenerator : public UActorComponent {
  GENERATED_BODY()

public:
  URansumInteriorGenerator();

protected:
  virtual void BeginPlay() override;

public:
  // --- Configuration ---
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior|Config")
  FVector InteriorBounds = FVector(2000.0f, 2000.0f, 400.0f);

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior|Config")
  int32 MinRooms = 1;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior|Config")
  int32 MaxRooms = 10;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interior|Config")
  bool bGenerateOnBeginPlay = false;

  // --- Generated Rooms ---
  UPROPERTY(BlueprintReadOnly, Category = "Interior|Runtime")
  TArray<FRansumRoom> GeneratedRooms;

  // --- Generation Functions ---
  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateInterior();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateShoppingMall();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateGasStation();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GeneratePoliceStation();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateCityHall();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateBank();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateHospital();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateSubwayStation();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateCasino();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void GenerateCarDealership();

  UFUNCTION(BlueprintCallable, Category = "Interior")
  void ClearInterior();

protected:
  // BSP tree subdivision
  void SubdivideSpace(const FBox &Space, int32 Depth, int32 MaxDepth);
  void CreateRoom(const FBox &RoomBounds, ERansumRoomType RoomType);

  // Prop placement
  void PlacePropsInRoom(FRansumRoom &Room);
  void PlaceFurniture(const FRansumRoom &Room);
  void PlaceLighting(const FRansumRoom &Room);

  // Door/window placement
  void PlaceDoors(FRansumRoom &Room);

  FRandomStream RandomStream;
};
