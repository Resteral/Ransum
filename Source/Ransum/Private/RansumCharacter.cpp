#include "RansumCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/StaticMeshActor.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InteractableInterface.h"
#include "InventoryComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "RansumBobber.h"
#include "RansumGameMode.h"
#include "RansumItemData.h"
#include "RansumPlant.h"
#include "RansumPlayerController.h"
#include "TimerManager.h"

#include "NiagaraFunctionLibrary.h"
#include "Sound/SoundBase.h"

#include "NiagaraSystem.h"
#include "RansumHUDWidget.h"

#include "RansumPlayerController.h"
#include "RansumPlayerState.h"

#include "RansumQuestComponent.h"
#include "RansumSkillComponent.h"
#include "RansumTrap.h"
#include "RansumTurret.h"

DEFINE_LOG_CATEGORY(LogRansum);

ARansumCharacter::ARansumCharacter() {
  // Set size for collision capsule
  GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

  // Don't rotate when the controller rotates. Let that just affect the camera.
  bUseControllerRotationPitch = false;
  bUseControllerRotationYaw = false;
  bUseControllerRotationRoll = false;

  // Configure character movement
  GetCharacterMovement()->bOrientRotationToMovement =
      true; // Character moves in the direction of input...
  GetCharacterMovement()->RotationRate =
      FRotator(0.0f, 500.0f, 0.0f); // ...at this rotation rate

  // Note: For custom gravity or simulation (e.g. swimming), settings go here.
  GetCharacterMovement()->JumpZVelocity = 700.f;
  GetCharacterMovement()->AirControl = 0.35f;
  GetCharacterMovement()->MaxWalkSpeed = 500.f;
  GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
  GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
  GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

  // Create a camera boom (pulls in towards the player if there is a collision)
  CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
  CameraBoom->SetupAttachment(RootComponent);
  CameraBoom->TargetArmLength =
      400.0f; // The camera follows at this distance behind the character
  CameraBoom->bUsePawnControlRotation =
      true; // Rotate the arm based on the controller

  // Create a follow camera
  FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
  FollowCamera->SetupAttachment(
      CameraBoom,
      USpringArmComponent::SocketName); // Attach the camera to the end of the
                                        // boom and let the boom adjust to match
                                        // the controller orientation
  FollowCamera->bUsePawnControlRotation =
      false; // Camera does not rotate relative to arm

  // Create a First Person CameraComponent
  FP_Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("FP_Camera"));
  FP_Camera->SetupAttachment(GetCapsuleComponent());
  FP_Camera->SetRelativeLocation(
      FVector(-10.f, 0.f, 60.f)); // Position the camera
  FP_Camera->bUsePawnControlRotation = true;

  HealthWidgetComp =
      CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthWidgetComp"));
  HealthWidgetComp->SetupAttachment(RootComponent);
  HealthWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
  HealthWidgetComp->SetDrawAtDesiredSize(true);
  // User must assign Widget Class in BP

  // Create Inventory Component
  InventoryComponent =
      CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
  InventoryComponent->SetIsReplicated(true);
  FP_Camera->SetActive(false); // Default to Third Person
}

void ARansumCharacter::BeginPlay() {
  // Call the base class
  Super::BeginPlay();

  // Add Input Mapping Context
  if (APlayerController *PlayerController =
          Cast<APlayerController>(Controller)) {
    if (UEnhancedInputLocalPlayerSubsystem *Subsystem =
            ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
                PlayerController->GetLocalPlayer())) {
      Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }
  }

  // Load Persistence & Bind Events
  if (HasAuthority()) {
    if (ARansumGameMode *GM = GetWorld()->GetAuthGameMode<ARansumGameMode>()) {
      GM->LoadCharacterInventory(this);
    }

    // Bind Inventory to Quests
    if (ARansumPlayerState *PS = GetPlayerState<ARansumPlayerState>()) {
      if (PS->QuestComponent && InventoryComponent) {
        InventoryComponent->OnItemAdded.RemoveDynamic(
            PS->QuestComponent,
            &URansumQuestComponent::OnItemAdded); // Prevent duplicates
        InventoryComponent->OnItemAdded.AddDynamic(
            PS->QuestComponent, &URansumQuestComponent::OnItemAdded);
      }
    }
  }

  // Initial Stat Application
  ApplyStats();
}

bool ARansumCharacter::Server_TryPlantSeed_Validate() { return true; }

void ARansumCharacter::Server_TryPlantSeed_Implementation() {
  if (!PlantClass || !SeedItemData || !InventoryComponent)
    return;

  if (InventoryComponent->HasItem(SeedItemData, 1)) {
    // Trace down to find ground
    FVector Start = GetActorLocation();
    FVector End = Start - FVector(0, 0, 500);
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility,
                                             Params)) {
      if (InventoryComponent->RemoveItem(SeedItemData, 1)) {
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        GetWorld()->SpawnActor<AActor>(PlantClass, Hit.Location,
                                       FRotator::ZeroRotator, SpawnParams);
        UE_LOG(LogRansum, Log, TEXT("Planted seed!"));
      }
    }
  }
}

void ARansumCharacter::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty> &OutLifetimeProps) const {
  Super::GetLifetimeReplicatedProps(OutLifetimeProps);
  DOREPLIFETIME(ARansumCharacter, bIsCarrying);
  DOREPLIFETIME(ARansumCharacter, CarriedObject);
  DOREPLIFETIME(ARansumCharacter, EquippedActors);
  DOREPLIFETIME(ARansumCharacter, CurrentBobber);
  DOREPLIFETIME(ARansumCharacter, Health);
  DOREPLIFETIME(ARansumCharacter, CurrentWeaponData);
  DOREPLIFETIME(ARansumCharacter, bIsRestrained);
  DOREPLIFETIME(ARansumCharacter, RestrainedBy);
}

void ARansumCharacter::PickupObject(AActor *ObjectToCarry) {
  if (HasAuthority()) {
    Server_PickupObject_Implementation(ObjectToCarry);
  } else {
    Server_PickupObject(ObjectToCarry);
  }
}

void ARansumCharacter::DropObject() {
  if (HasAuthority()) {
    Server_DropObject_Implementation();
  } else {
    Server_DropObject();
  }
}

// --- Equipment Implementation ---

void ARansumCharacter::EquipItem(URansumItemData *ItemToEquip) {
  if (!ItemToEquip)
    return;
  if (HasAuthority())
    Server_EquipItem_Implementation(ItemToEquip);
  else
    Server_EquipItem(ItemToEquip);
}

void ARansumCharacter::UnequipItem(EEquipmentSlot Slot) {
  if (HasAuthority())
    Server_UnequipItem_Implementation(Slot);
  else
    Server_UnequipItem(Slot);
}

bool ARansumCharacter::Server_EquipItem_Validate(URansumItemData *ItemToEquip) {
  return true;
}
void ARansumCharacter::Server_EquipItem_Implementation(
    URansumItemData *ItemToEquip) {
  if (!ItemToEquip || ItemToEquip->EquipmentSlot == EEquipmentSlot::None)
    return;

  // 1. Unequip existing item in this slot
  Server_UnequipItem_Implementation(ItemToEquip->EquipmentSlot);

  // 2. Determine Socket
  FName SocketName = NAME_None;
  switch (ItemToEquip->EquipmentSlot) {
  case EEquipmentSlot::Primary:
    SocketName = TEXT("Holster_R");
    break;
  case EEquipmentSlot::Secondary:
    SocketName = TEXT("Holster_L");
    break;
  case EEquipmentSlot::Back:
    SocketName = TEXT("Spine_Socket");
    break;
  case EEquipmentSlot::Head:
    SocketName = TEXT("Head_Socket");
    break;
  }

  if (SocketName.IsNone())
    return;

  // 3. Spawn Actor
  AActor *NewEquip = nullptr;
  if (ItemToEquip->EquipmentActorClass) {
    NewEquip = GetWorld()->SpawnActor<AActor>(ItemToEquip->EquipmentActorClass,
                                              GetActorTransform());
  } else if (ItemToEquip->EquippedMesh) {
    // Spawn generic static mesh actor
    AStaticMeshActor *MeshActor = GetWorld()->SpawnActor<AStaticMeshActor>(
        GetActorLocation(), GetActorRotation());
    MeshActor->SetMobility(EComponentMobility::Movable);
    MeshActor->GetStaticMeshComponent()->SetStaticMesh(
        ItemToEquip->EquippedMesh);
    MeshActor->GetStaticMeshComponent()->SetCollisionProfileName(
        TEXT("NoCollision"));
    MeshActor->GetStaticMeshComponent()->SetCollisionProfileName(
        TEXT("NoCollision"));
    NewEquip = MeshActor;
  }

  if (NewEquip) {
    NewEquip->SetReplicates(true);
    // ...
    // 4. Setup and Attach
    NewEquip->SetOwner(this);
    // Tag with slot for easy retrieval
    FString SlotTag =
        FString::Printf(TEXT("Slot_%d"), (int32)ItemToEquip->EquipmentSlot);
    NewEquip->Tags.Add(FName(*SlotTag));

    if (GetMesh()->DoesSocketExist(SocketName)) {
      NewEquip->AttachToComponent(
          GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale,
          SocketName);
    } else {
      NewEquip->AttachToComponent(
          GetMesh(), FAttachmentTransformRules::SnapToTargetIncludingScale);
    }

    EquippedActors.Add(NewEquip);

    // Track Data if weapon
    if (ItemToEquip->EquipmentSlot == EEquipmentSlot::Primary ||
        ItemToEquip->bIsWeapon) {
      CurrentWeaponData = ItemToEquip;
    }
  }
}

bool ARansumCharacter::Server_UnequipItem_Validate(EEquipmentSlot Slot) {
  return true;
}
void ARansumCharacter::Server_UnequipItem_Implementation(EEquipmentSlot Slot) {
  FString SlotTag = FString::Printf(TEXT("Slot_%d"), (int32)Slot);
  FName TagName(*SlotTag);

  for (int32 i = EquippedActors.Num() - 1; i >= 0; i--) {
    AActor *Actor = EquippedActors[i];
    if (Actor && Actor->ActorHasTag(TagName)) {
      Actor->Destroy();
      EquippedActors.RemoveAt(i);

      // Clear Weapon Data if unequipped
      if (CurrentWeaponData && CurrentWeaponData->EquipmentSlot == Slot) {
        CurrentWeaponData = nullptr;
      }
      return; // Only one item per slot
    } else if (!Actor) {
      EquippedActors.RemoveAt(i); // Cleanup nulls
    }
  }
}

// --- Furniture Implementation ---
void ARansumCharacter::TryPlaceFurniture(URansumItemData *ItemToPlace) {
  if (!ItemToPlace || !ItemToPlace->FurnitureActorClass)
    return;

  // Line trace to find placement spot
  if (!FollowCamera)
    return;

  FVector Start = FollowCamera->GetComponentLocation();
  FVector End = Start + (FollowCamera->GetForwardVector() * 500.0f); // 5m reach

  FHitResult Hit;
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(this);

  if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility,
                                           Params)) {
    // Found a spot
    FVector PlaceLoc = Hit.Location;
    FRotator PlaceRot = FRotator::ZeroRotator;

    // Check Authority
    if (HasAuthority()) {
      Server_PlaceFurniture_Implementation(ItemToPlace, PlaceLoc, PlaceRot);
    } else {
      Server_PlaceFurniture(ItemToPlace, PlaceLoc, PlaceRot);
    }
  }
}

bool ARansumCharacter::Server_PlaceFurniture_Validate(
    URansumItemData *ItemToPlace, FVector Location, FRotator Rotation) {
  return true;
}
void ARansumCharacter::Server_PlaceFurniture_Implementation(
    URansumItemData *ItemToPlace, FVector Location, FRotator Rotation) {
  if (!ItemToPlace || !ItemToPlace->FurnitureActorClass || !InventoryComponent)
    return;

  if (InventoryComponent->HasItem(ItemToPlace, 1)) {
    if (InventoryComponent->RemoveItem(ItemToPlace, 1)) {
      FActorSpawnParameters SpawnParams;
      SpawnParams.Owner = this;
      SpawnParams.SpawnCollisionHandlingOverride =
          ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

      GetWorld()->SpawnActor<AActor>(ItemToPlace->FurnitureActorClass, Location,
                                     Rotation, SpawnParams);
      UE_LOG(LogTemp, Log, TEXT("Furniture Spawned: %s"),
             *ItemToPlace->Name.ToString());
    }
  }
}

void ARansumCharacter::TryFishing() {
  // Toggle: Cast or Reel
  if (CurrentBobber) {
    Server_StopFishing();
  } else {
    // Check if holding rod?
    // assuming "Use" logic checks equipped item.
    // For simplicity, we just call Server, which validates item.
    Server_StartFishing();
  }
}

bool ARansumCharacter::Server_StartFishing_Validate() { return true; }
void ARansumCharacter::Server_StartFishing_Implementation() {
  // 1. Validate Rod
  // Assume current "EquippedItem" logic. We implemented Equipment logic in
  // Phase 4. However, I don't recall exposing "GetEquippedItem(Primary)". Let's
  // assume for prototype we assume "SelectedItem" or "Primary" slot. Or check
  // StartFishing called explicitly when Rod is active.

  // Simplification: Check Inventory for ANY Rod if no specific Equip system
  // active in API. BUT we did implement EquipItem. Let's check
  // `AttachedActors`.

  // For now, assume player has "Rod" item and we just spawn bobber.
  // Ideally: const URansumItemData* Rod = GetEquippedItem();
  // if (!Rod || !Rod->bIsFishingRod) return;

  if (CurrentBobber)
    return;

  // Spawn Bobber
  if (UWorld *World = GetWorld()) {
    FVector VerifySpawnLocation = GetActorLocation() +
                                  GetActorForwardVector() * 100.f +
                                  FVector(0, 0, 50);
    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = this;

    // Use default class or from hypothetical Rod Item
    // For prototype, we load class manually or use default if we can't find
    // item. Let's just spawn ARansumBobber if we included it. We need #include
    // "RansumBobber.h"

    CurrentBobber = World->SpawnActor<ARansumBobber>(
        ARansumBobber::StaticClass(), VerifySpawnLocation, GetControlRotation(),
        SpawnParams);
    if (CurrentBobber) {
      CurrentBobber->Initialize(this);
    }
  }
}

bool ARansumCharacter::Server_StopFishing_Validate() { return true; }
void ARansumCharacter::Server_StopFishing_Implementation() {
  if (CurrentBobber) {
    // Check Catch
    if (CurrentBobber->bHasFish && InventoryComponent) {
      // Give Fish
      // Need a Fish Item Data Asset.
      // For now, notify: "Caught Fish!"
      // Create transient fish item or give specific one.
      UE_LOG(LogTemp, Log, TEXT("Caught a Fish!"));

      // Give random reward? Or specific "Fish" item.
      // In real game: Loading URansumItemData from asset path "Fish".
    }

    CurrentBobber->Destroy();
    CurrentBobber = nullptr;
  }
}

// --------------------------------

bool ARansumCharacter::Server_PickupObject_Validate(AActor *ObjectToCarry) {
  return true;
}
void ARansumCharacter::Server_PickupObject_Implementation(
    AActor *ObjectToCarry) {
  if (bIsCarrying || !ObjectToCarry)
    return;

  bIsCarrying = true;
  CarriedObject = ObjectToCarry;

  // Disable physics and collision on the carried object so it doesn't push us
  if (UPrimitiveComponent *RootPrim =
          Cast<UPrimitiveComponent>(CarriedObject->GetRootComponent())) {
    RootPrim->SetSimulatePhysics(false);
    RootPrim->SetCollisionProfileName(TEXT("NoCollision"));
  }

  // Attach to mesh
  // Note: You need a socket named "CarrySocket" on your character mesh!
  FName SocketName = TEXT("CarrySocket");
  if (GetMesh()->DoesSocketExist(SocketName)) {
    CarriedObject->AttachToComponent(
        GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale,
        SocketName);
  } else {
    // Fallback if socket missing (e.g. in tests without mesh asset)
    CarriedObject->AttachToComponent(
        GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
  }
}

bool ARansumCharacter::Server_DropObject_Validate() { return true; }
void ARansumCharacter::Server_DropObject_Implementation() {
  if (!bIsCarrying || !CarriedObject)
    return;

  CarriedObject->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

  // Re-enable physics
  if (UPrimitiveComponent *RootPrim =
          Cast<UPrimitiveComponent>(CarriedObject->GetRootComponent())) {
    RootPrim->SetSimulatePhysics(true);
    RootPrim->SetCollisionProfileName(
        TEXT("PhysicsActor")); // Or whatever default profile you use
  }

  bIsCarrying = false;
  CarriedObject = nullptr;
}

class UInventoryComponent *ARansumCharacter::GetInventoryComponent() const {
  return InventoryComponent;
}

//////////////////////////////////////////////////////////////////////////
// Input

void ARansumCharacter::SetupPlayerInputComponent(
    UInputComponent *PlayerInputComponent) {
  // Set up action bindings
  if (UEnhancedInputComponent *EnhancedInputComponent =
          Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

    // Jumping
    EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this,
                                       &ACharacter::Jump);
    EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed,
                                       this, &ACharacter::StopJumping);

    // Moving
    EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered,
                                       this, &ARansumCharacter::Move);

    // Looking
    EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered,
                                       this, &ARansumCharacter::Look);

    // Interaction
    EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started,
                                       this, &ARansumCharacter::OnInteract);

    // Inventory
    if (InventoryAction) {
      EnhancedInputComponent->BindAction(InventoryAction,
                                         ETriggerEvent::Started, this,
                                         &ARansumCharacter::OnToggleInventory);
    }

    // Combat
    if (FireAction) {
      EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started,
                                         this,
                                         &ARansumCharacter::StartRedLight);
      EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed,
                                         this, &ARansumCharacter::StopRedLight);
    }

    // UI Toggles
    if (SkillAction) {
      EnhancedInputComponent->BindAction(SkillAction, ETriggerEvent::Started,
                                         this,
                                         &ARansumCharacter::OnToggleSkillMenu);
    }

    if (QuestAction) {
      EnhancedInputComponent->BindAction(QuestAction, ETriggerEvent::Started,
                                         this,
                                         &ARansumCharacter::OnToggleQuestMenu);
    }

    if (ToggleCameraAction) {
      EnhancedInputComponent->BindAction(ToggleCameraAction,
                                         ETriggerEvent::Started, this,
                                         &ARansumCharacter::ToggleCamera);
    }
  }
}

void ARansumCharacter::OnToggleInventory() {
  if (ARansumPlayerController *PC = Cast<ARansumPlayerController>(Controller)) {
    PC->ToggleInventory();
  }
}

void ARansumCharacter::OnToggleSkillMenu() {
  if (ARansumPlayerController *PC = Cast<ARansumPlayerController>(Controller)) {
    PC->ToggleSkills();
  }
}

void ARansumCharacter::OnToggleQuestMenu() {
  if (ARansumPlayerController *PC = Cast<ARansumPlayerController>(Controller)) {
    PC->ToggleQuests();
  }
}

void ARansumCharacter::Move(const FInputActionValue &Value) {
  // input is a Vector2D
  FVector2D MovementVector = Value.Get<FVector2D>();

  if (Controller != nullptr) {
    // find out which way is forward
    const FRotator Rotation = Controller->GetControlRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);

    // get forward vector
    const FVector ForwardDirection =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

    // get right vector
    const FVector RightDirection =
        FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    // add movement
    AddMovementInput(ForwardDirection, MovementVector.Y);
    AddMovementInput(RightDirection, MovementVector.X);
  }
}

void ARansumCharacter::Look(const FInputActionValue &Value) {
  // input is a Vector2D
  FVector2D LookAxisVector = Value.Get<FVector2D>();

  if (Controller != nullptr) {
    // add yaw and pitch input to controller
    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(LookAxisVector.Y);
  }
}

void ARansumCharacter::OnInteract() {
  if (!FollowCamera)
    return;

  FVector Start = FollowCamera->GetComponentLocation();
  FVector End =
      Start + (FollowCamera->GetForwardVector() * InteractionDistance);

  Server_Interact(Start, End);
}

// --- Furniture Placement ---

void ARansumCharacter::Server_Interact_Implementation(FVector TraceStart,
                                                      FVector TraceEnd) {
  FHitResult Hit;
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(this);

  GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd,
                                       ECC_Visibility, Params);

  if (Hit.GetActor() && Hit.GetActor()->Implements<UInteractableInterface>()) {
    // Execute interface call
    IInteractableInterface::Execute_Interact(Hit.GetActor(), this);
  }
}

bool ARansumCharacter::Server_Interact_Validate(FVector TraceStart,
                                                FVector TraceEnd) {
  return true; // Add security checks here (distance, blockers)
}

// --- Restraint Logic ---

bool ARansumCharacter::Server_Restrain_Validate(ARansumCharacter *Target) {
  return true;
}
void ARansumCharacter::Server_Restrain_Implementation(
    ARansumCharacter *Target) {
  if (!Target || Target == this || Target->bIsRestrained)
    return;

  if (GetDistanceTo(Target) > 300.0f)
    return;

  bool bHasZiptie = false;
  URansumItemData *ItemUsed = nullptr;

  if (CurrentWeaponData &&
      CurrentWeaponData->UsageType == EItemUsageType::Restraint) {
    bHasZiptie = true;
    ItemUsed = CurrentWeaponData;
  }

  if (bHasZiptie) {
    Target->RestrainedBy = this;
    Target->bIsRestrained = true;
    Target->OnRep_IsRestrained();
  }
}

bool ARansumCharacter::Server_Release_Validate(ARansumCharacter *Target) {
  return true;
}
void ARansumCharacter::Server_Release_Implementation(ARansumCharacter *Target) {
  if (Target && Target->bIsRestrained) {
    Target->bIsRestrained = false;
    Target->RestrainedBy = nullptr;
    Target->OnRep_IsRestrained();
  }
}

bool ARansumCharacter::Server_DragCharacter_Validate(ARansumCharacter *Target) {
  return true;
}
void ARansumCharacter::Server_DragCharacter_Implementation(
    ARansumCharacter *Target) {
  if (Target && Target->bIsRestrained && !bIsCarrying) {
    Target->AttachToComponent(
        GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale,
        "DragSocket");
    Target->SetActorEnableCollision(false);
    bIsCarrying = true;
    CarriedObject = Target;
  }
}

bool ARansumCharacter::Server_StopDragging_Validate() { return true; }
void ARansumCharacter::Server_StopDragging_Implementation() {
  if (bIsCarrying && CarriedObject) {
    if (ARansumCharacter *Target = Cast<ARansumCharacter>(CarriedObject)) {
      Target->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
      Target->SetActorEnableCollision(true);
    }
    bIsCarrying = false;
    CarriedObject = nullptr;
  }
}

// --- Combat System Implementation ---

float ARansumCharacter::TakeDamage(float DamageAmount,
                                   struct FDamageEvent const &DamageEvent,
                                   class AController *EventInstigator,
                                   AActor *DamageCauser) {
  if (Health <= 0.0f)
    return 0.0f;

  float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent,
                                         EventInstigator, DamageCauser);
  ActualDamage = FMath::Min(ActualDamage, Health);

  Health -= ActualDamage;
  UE_LOG(LogRansum, Log, TEXT("Player %s took %f damage. Health: %f"),
         *GetName(), ActualDamage, Health);

  if (Health <= 0.0f) {
    // Die
    GetMesh()->SetSimulatePhysics(true);
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // Notify GameMode
    if (ARansumGameMode *GM =
            Cast<ARansumGameMode>(UGameplayStatics::GetGameMode(this))) {
      GM->OnPlayerKilled(GetController(), EventInstigator, DamageCauser);
    }
  }

  return ActualDamage;
}

void ARansumCharacter::OnRep_IsRestrained() {
  if (bIsRestrained) {
    // Disable Input if locally controlled
    if (IsPlayerControlled() && IsLocallyControlled()) {
      if (APlayerController *PC = Cast<APlayerController>(Controller)) {
        PC->SetIgnoreMoveInput(true);
        PC->SetIgnoreLookInput(true);
      }
    }

    // Play Animation? (AnimBlueprint usually reads state)
  } else {
    if (IsPlayerControlled() && IsLocallyControlled()) {
      if (APlayerController *PC = Cast<APlayerController>(Controller)) {
        PC->SetIgnoreMoveInput(false);
        PC->SetIgnoreLookInput(false);
      }
    }
  }
}

void ARansumCharacter::OnRep_Health() {
  // Update UI or play flinch anim
  OnHealthUpdated(Health, MaxHealth);
}

void ARansumCharacter::StartRedLight() {
  GetWorldTimerManager().SetTimer(
      FireTimerHandle, this, &ARansumCharacter::FireShot, 0.5f, true, 0.0f);
}

void ARansumCharacter::StopRedLight() {
  GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void ARansumCharacter::FireShot() {
  // Check Construction Mode
  if (CurrentWeaponData &&
      CurrentWeaponData->UsageType == EItemUsageType::Construction) {
    TryPlaceFurniture(CurrentWeaponData);
    return;
  }

  FVector Start;
  FVector ShootDir;

  if (IsPlayerControlled() && FollowCamera) {
    Start = FollowCamera->GetComponentLocation();
    ShootDir = FollowCamera->GetForwardVector();
  } else {
    // AI Logic: Use Eyes or Actor Forward
    Start =
        GetActorLocation() + FVector(0, 0, 60.0f); // Eye height approximation
    ShootDir = GetActorForwardVector();
  }

  Server_FireShot(Start, ShootDir);
}

bool ARansumCharacter::Server_FireShot_Validate(FVector TraceStart,
                                                FVector TraceDir) {
  return true;
}
void ARansumCharacter::Server_FireShot_Implementation(FVector TraceStart,
                                                      FVector TraceDir) {
  FHitResult Hit;
  FCollisionQueryParams Params;
  Params.AddIgnoredActor(this);

  // Call FX Multicast
  Multicast_FireFX(TraceStart, TraceDir);

  float Range = 5000.0f;
  if (CurrentWeaponData && CurrentWeaponData->Range > 0)
    Range = CurrentWeaponData->Range;

  FVector End = TraceStart + (TraceDir * Range); // Enforce range

  if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, End, ECC_Visibility,
                                           Params)) {
    if (AActor *HitActor = Hit.GetActor()) {
      float Damage = 25.0f; // Default
      if (CurrentWeaponData)
        Damage = CurrentWeaponData->Damage;

      UGameplayStatics::ApplyPointDamage(HitActor, Damage, TraceDir, Hit,
                                         GetController(), this,
                                         UDamageType::StaticClass());

      // Client-Side Hit Marker
      if (IsPlayerControlled() && IsLocallyControlled()) {
        if (ARansumPlayerController *PC =
                Cast<ARansumPlayerController>(Controller)) {
          if (URansumHUDWidget *HUD = PC->GetHUDWidget()) {
            HUD->PlayHitMarker();
          }
        }
      }
    }
  }
}

// --- Interface Implementation ---

FText ARansumCharacter::GetInteractionPrompt_Implementation() {
  if (bIsRestrained)
    return FText::FromString("Drag / Release");
  return FText::FromString("Restrain (Requires Ziptie)");
}

void ARansumCharacter::Interact_Implementation(AActor *Interactor) {
  if (ARansumCharacter *PlayerInteractor = Cast<ARansumCharacter>(Interactor)) {
    // 1. If we are restrained:
    if (bIsRestrained) {
      // Drag or Release
      // Priority: Release if tool? Or Drag default?
      // Let's say Drag default.

      // Toggle Drag
      if (PlayerInteractor->bIsCarrying &&
          PlayerInteractor->CarriedObject == this) {
        PlayerInteractor->Server_StopDragging();
      } else if (!PlayerInteractor->bIsCarrying) {
        PlayerInteractor->Server_DragCharacter(this);
      }
    } else {
      // 2. Try Restrain
      PlayerInteractor->Server_Restrain(this);
    }
  }
}

void ARansumCharacter::Multicast_FireFX_Implementation(
    const FVector &Location, const FVector &Direction) {
  if (CurrentWeaponData) {
    // Sound
    if (CurrentWeaponData->UseSound) {
      UGameplayStatics::PlaySoundAtLocation(this, CurrentWeaponData->UseSound,
                                            Location);
    }

    // Muzzle Flash
    if (CurrentWeaponData->MuzzleFlashVFX) {
      UNiagaraFunctionLibrary::SpawnSystemAtLocation(
          GetWorld(), CurrentWeaponData->MuzzleFlashVFX, Location,
          Direction.Rotation());
    }
  }
}

// --- Stats ---
void ARansumCharacter::ApplyStats() {
  if (ARansumPlayerState *PS = GetPlayerState<ARansumPlayerState>()) {
    if (PS->SkillComponent) {
      // Update Stats needed
      PS->SkillComponent->RecalculateStats(); // Ensure fresh

      // Speed
      float ExtraSpeed = PS->SkillComponent->GetTotalStatModifier(
          ERansumStatType::MovementSpeed);
      if (GetCharacterMovement()) {
        // Base speed 600 + Extra
        GetCharacterMovement()->MaxWalkSpeed = 600.0f + ExtraSpeed;
        // Note: If you have sprinting, apply logic there too.
      }

      // Health?
      // If we had max health logic, we would update it here.
    }
  }
}

void ARansumCharacter::ToggleCamera() {
  if (FollowCamera && FP_Camera) {
    bool bFirstPersonActive = FP_Camera->IsActive();

    // Toggle
    FP_Camera->SetActive(!bFirstPersonActive);
    FollowCamera->SetActive(bFirstPersonActive);

    // Optional: Adjust rotation settings based on view
    if (!bFirstPersonActive) // Switching TO First Person
    {
      bUseControllerRotationYaw = true;
      GetMesh()->SetOwnerNoSee(true); // Hide mesh in FPS
    } else                            // Switching TO Third Person
    {
      bUseControllerRotationYaw = false;
      GetMesh()->SetOwnerNoSee(false); // Show mesh in TPS
    }
  }
}
