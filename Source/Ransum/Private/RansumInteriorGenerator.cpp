#include "RansumInteriorGenerator.h"
#include "Engine/World.h"

URansumInteriorGenerator::URansumInteriorGenerator() {
  PrimaryComponentTick.bCanEverTick = false;

  InteriorBounds = FVector(2000.0f, 2000.0f, 400.0f);
  MinRooms = 1;
  MaxRooms = 10;
  bGenerateOnBeginPlay = false;
}

void URansumInteriorGenerator::BeginPlay() {
  Super::BeginPlay();

  if (bGenerateOnBeginPlay) {
    GenerateInterior();
  }
}

void URansumInteriorGenerator::GenerateInterior() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating generic interior"));

  ClearInterior();
  RandomStream.Initialize(FMath::Rand());

  // BSP subdivision for room layout
  int32 RoomCount = RandomStream.RandRange(MinRooms, MaxRooms);
  int32 Depth = FMath::CeilToInt(FMath::Log2(static_cast<float>(RoomCount)));

  FBox RootSpace(FVector::ZeroVector - InteriorBounds / 2,
                 FVector::ZeroVector + InteriorBounds / 2);
  SubdivideSpace(RootSpace, 0, Depth);

  // Place props in rooms
  for (FRansumRoom &Room : GeneratedRooms) {
    PlacePropsInRoom(Room);
  }

  UE_LOG(LogTemp, Log, TEXT("  Generated %d rooms"), GeneratedRooms.Num());
}

void URansumInteriorGenerator::GenerateShoppingMall() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating shopping mall interior"));

  ClearInterior();
  RandomStream.Initialize(FMath::Rand());

  // TODO: Implement mall-specific layout
  // - Central hallways
  // - Store fronts along hallways
  // - Food court area
  // - Anchor stores at ends
  // - Restrooms

  UE_LOG(LogTemp, Log, TEXT("  Shopping mall generation (placeholder)"));
}

void URansumInteriorGenerator::GenerateGasStation() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating gas station interior"));

  ClearInterior();

  // Simple layout: convenience store + restroom
  FBox StoreArea(FVector(-500, -500, 0), FVector(500, 500, 300));
  CreateRoom(StoreArea, ERansumRoomType::Store);

  FBox Restroom(FVector(500, -200, 0), FVector(700, 200, 300));
  CreateRoom(Restroom, ERansumRoomType::Bathroom);
}

void URansumInteriorGenerator::GeneratePoliceStation() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating police station interior"));

  ClearInterior();

  // TODO: Implement police station layout
  // - Jail cells
  // - Booking area
  // - Evidence room
  // - Offices
}

void URansumInteriorGenerator::GenerateCityHall() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating city hall interior"));

  ClearInterior();

  // TODO: Implement city hall layout
  // - Lobby
  // - Offices
  // - Records room
  // - Meeting chambers
}

void URansumInteriorGenerator::GenerateBank() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating bank interior"));

  ClearInterior();

  // TODO: Implement bank layout
  // - Lobby with teller windows
  // - Vault
  // - ATM area
  // - Security office
}

void URansumInteriorGenerator::GenerateHospital() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating hospital interior"));

  ClearInterior();

  // TODO: Implement hospital layout
  // - Emergency room
  // - Patient rooms
  // - Pharmacy
  // - Operating rooms
}

void URansumInteriorGenerator::GenerateSubwayStation() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating subway station interior"));

  ClearInterior();

  // TODO: Implement subway station layout
  // - Underground platforms
  // - Ticket booths
  // - Turnstiles
  // - Tracks
}

void URansumInteriorGenerator::GenerateCasino() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating casino interior"));

  ClearInterior();

  // TODO: Implement casino layout
  // - Gaming floor (slots, tables)
  // - VIP rooms
  // - Cashier
  // - Bar
}

void URansumInteriorGenerator::GenerateCarDealership() {
  UE_LOG(LogTemp, Log,
         TEXT("RansumInteriorGenerator: Generating car dealership interior"));

  ClearInterior();

  // TODO: Implement dealership layout
  // - Showroom floor
  // - Vehicle displays
  // - Financing office
  // - Service area
}

void URansumInteriorGenerator::ClearInterior() {
  for (FRansumRoom &Room : GeneratedRooms) {
    for (AActor *Prop : Room.SpawnedProps) {
      if (Prop && IsValid(Prop)) {
        Prop->Destroy();
      }
    }
  }

  GeneratedRooms.Empty();
}

// ============================================================================
// BSP SUBDIVISION
// ============================================================================

void URansumInteriorGenerator::SubdivideSpace(const FBox &Space, int32 Depth,
                                              int32 MaxDepth) {
  if (Depth >= MaxDepth) {
    // Create leaf room
    CreateRoom(Space, ERansumRoomType::Generic);
    return;
  }

  // Choose split axis (horizontal or vertical)
  bool bSplitHorizontal = RandomStream.FRand() > 0.5f;

  FVector Min = Space.Min;
  FVector Max = Space.Max;
  FVector Size = Max - Min;

  if (bSplitHorizontal && Size.Y > 400.0f) {
    // Split along Y axis
    float SplitY =
        RandomStream.FRandRange(Min.Y + Size.Y * 0.3f, Min.Y + Size.Y * 0.7f);

    FBox Space1(Min, FVector(Max.X, SplitY, Max.Z));
    FBox Space2(FVector(Min.X, SplitY, Min.Z), Max);

    SubdivideSpace(Space1, Depth + 1, MaxDepth);
    SubdivideSpace(Space2, Depth + 1, MaxDepth);
  } else if (!bSplitHorizontal && Size.X > 400.0f) {
    // Split along X axis
    float SplitX =
        RandomStream.FRandRange(Min.X + Size.X * 0.3f, Min.X + Size.X * 0.7f);

    FBox Space1(Min, FVector(SplitX, Max.Y, Max.Z));
    FBox Space2(FVector(SplitX, Min.Y, Min.Z), Max);

    SubdivideSpace(Space1, Depth + 1, MaxDepth);
    SubdivideSpace(Space2, Depth + 1, MaxDepth);
  } else {
    // Too small to split, create room
    CreateRoom(Space, ERansumRoomType::Generic);
  }
}

void URansumInteriorGenerator::CreateRoom(const FBox &RoomBounds,
                                          ERansumRoomType RoomType) {
  FRansumRoom Room;
  Room.RoomType = RoomType;
  Room.Bounds = RoomBounds;

  PlaceDoors(Room);

  GeneratedRooms.Add(Room);
}

// ============================================================================
// PROP PLACEMENT
// ============================================================================

void URansumInteriorGenerator::PlacePropsInRoom(FRansumRoom &Room) {
  PlaceFurniture(Room);
  PlaceLighting(Room);
}

void URansumInteriorGenerator::PlaceFurniture(const FRansumRoom &Room) {
  // TODO: Spawn furniture based on room type
}

void URansumInteriorGenerator::PlaceLighting(const FRansumRoom &Room) {
  // TODO: Spawn lights based on room size
}

void URansumInteriorGenerator::PlaceDoors(FRansumRoom &Room) {
  // TODO: Place doors on room boundaries
  // For now, just add a default door location
  FVector Center = Room.Bounds.GetCenter();
  FVector DoorLocation =
      FVector(Room.Bounds.Min.X, Center.Y, Room.Bounds.Min.Z);
  Room.DoorLocations.Add(DoorLocation);
}
