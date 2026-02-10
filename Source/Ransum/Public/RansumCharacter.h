// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InteractableInterface.h"
#include "RansumCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogRansum, Log, All);

UCLASS(config = Game)
class RANSUM_API ARansumCharacter : public ACharacter,
                                    public IInteractableInterface {
  GENERATED_BODY()

  /** Camera boom positioning the camera behind the character */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera,
            meta = (AllowPrivateAccess = "true"))
  USpringArmComponent *CameraBoom;

  /** Follow camera */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera,
            meta = (AllowPrivateAccess = "true"))
  UCameraComponent *FollowCamera;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = UI,
            meta = (AllowPrivateAccess = "true"))
  class UWidgetComponent *HealthWidgetComp;

  // --- Ransum Components ---Camera */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera,
            meta = (AllowPrivateAccess = "true"))
  UCameraComponent *FP_Camera;

  /** Interact Input Action */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  UInputAction *InteractAction;

  /** Max distance for interaction check */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Interaction,
            meta = (AllowPrivateAccess = "true"))
  float InteractionDistance = 300.0f;

  /** Inventory Component */
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Inventory,
            meta = (AllowPrivateAccess = "true"))
  class UInventoryComponent *InventoryComponent;

protected:
  /** Called for interaction input */
  void OnInteract();

  /** Server RPC to perform interaction */
  UFUNCTION(Server, Reliable, WithValidation)
  void Server_Interact(FVector TraceStart, FVector TraceEnd);

  /** Server RPC to plant a seed */
  UFUNCTION(Server, Reliable, WithValidation, BlueprintCallable,
            Category = "Ransum|Farming")
  void Server_TryPlantSeed();

  // --- Interact Interface ---
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;
  // --------------------------

  /** Called for movement input */
  void Move(const FInputActionValue &Value);

  /** Called for look input */
  void Look(const FInputActionValue &Value);

protected:
  // APawn interface
  virtual void SetupPlayerInputComponent(
      class UInputComponent *PlayerInputComponent) override;

  // To add mapping context
  virtual void BeginPlay();

  virtual void GetLifetimeReplicatedProps(
      TArray<FLifetimeProperty> &OutLifetimeProps) const override;

public:
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ransum|Farming")
  TSubclassOf<class ARansumPlant> PlantClass;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ransum|Farming")
  class URansumItemData *SeedItemData;

  // --- Physical Carrying ---
  UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly,
            Category = "Ransum|Carrying")
  bool bIsCarrying;

  UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly,
            Category = "Ransum|Carrying")
  AActor *CarriedObject;

  UFUNCTION(BlueprintCallable, Category = "Ransum|Carrying")
  void PickupObject(AActor *ObjectToCarry);

  UFUNCTION(BlueprintCallable, Category = "Ransum|Carrying")
  void DropObject();

  // --- Stats ---
  UFUNCTION(BlueprintCallable, Category = "Ransum|Stats")
  void ApplyStats();

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_PickupObject(AActor *ObjectToCarry);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_DropObject();

  // --- Equipment System ---
  UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly,
            Category = "Ransum|Equipment")
  TArray<AActor *> EquippedActors; // Simple array for replication, though Map
                                   // is better for logic.
  // TMap isn't replicated easily. Use an array or fixed slots.

  UFUNCTION(BlueprintCallable, Category = "Ransum|Equipment")
  void EquipItem(class URansumItemData *ItemToEquip);

  UFUNCTION(BlueprintCallable, Category = "Ransum|Equipment")
  void UnequipItem(EEquipmentSlot Slot);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_EquipItem(class URansumItemData *ItemToEquip);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_UnequipItem(EEquipmentSlot Slot);

  UPROPERTY(Replicated)
  class URansumItemData *CurrentWeaponData;
  // -------------------------

  // --- Housing / Furniture ---
  UFUNCTION(BlueprintCallable, Category = "Ransum|Housing")
  void TryPlaceFurniture(class URansumItemData *ItemToPlace);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_PlaceFurniture(class URansumItemData *ItemToPlace,
                             FVector Location, FRotator Rotation);
  // ---------------------------

  // --- Combat System ---
  UPROPERTY(Replicated, EditAnywhere, BlueprintReadOnly,
            Category = "Ransum|Health")
  float Health = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ransum|Health")
  float MaxHealth = 100.0f;

  virtual float TakeDamage(float DamageAmount,
                           struct FDamageEvent const &DamageEvent,
                           class AController *EventInstigator,
                           AActor *DamageCauser) override;

  UFUNCTION()
  void OnRep_Health();

  UFUNCTION(BlueprintImplementableEvent, Category = "Ransum|UI")
  void OnHealthUpdated(float NewHealth, float NewMaxHealth);

  UFUNCTION(BlueprintCallable, Category = "Ransum|Combat")
  void StartRedLight(); // Debug name for 'Fire'

  UFUNCTION(BlueprintCallable, Category = "Ransum|Combat")
  void StopRedLight();

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_FireShot(FVector TraceStart, FVector TraceDir);

  UFUNCTION(NetMulticast, Unreliable)
  void Multicast_FireFX(const FVector &Location, const FVector &Direction);

  FTimerHandle FireTimerHandle;
  void FireShot();
  // ---------------------

  // --- Kidnapping / Restraint ---
  UPROPERTY(ReplicatedUsing = OnRep_IsRestrained, BlueprintReadOnly,
            Category = "Restraint")
  bool bIsRestrained;

  UFUNCTION()
  void OnRep_IsRestrained();

  UPROPERTY(Replicated, BlueprintReadOnly, Category = "Restraint")
  AActor *RestrainedBy; // Who tied us up? (For Dragging)

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_Restrain(ARansumCharacter *Target);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_Release(ARansumCharacter *Target);

  // Dragging
  UFUNCTION(Server, Reliable, WithValidation)
  void Server_DragCharacter(ARansumCharacter *Target);

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_StopDragging();
  // ------------------------------

public:
  ARansumCharacter();

  /** Returns CameraBoom subobject **/
  FORCEINLINE class USpringArmComponent *GetCameraBoom() const {
    return CameraBoom;
  }
  /** Returns FollowCamera subobject **/
  FORCEINLINE class UCameraComponent *GetFollowCamera() const {
    return FollowCamera;
  }
  /** Returns InventoryComponent subobject **/
  class UInventoryComponent *GetInventoryComponent() const;

  /** MappingContext */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputMappingContext *DefaultMappingContext;

  /** Jump Input Action */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *JumpAction;

  /** Move Input Action */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *MoveAction;

  /** Look Input Action */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *LookAction;

  /** Inventory Input Action */
  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *InventoryAction;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *FireAction;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *SkillAction;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *QuestAction;

  UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input,
            meta = (AllowPrivateAccess = "true"))
  class UInputAction *ToggleCameraAction;

  void OnToggleInventory();
  void OnToggleSkillMenu();
  void OnToggleQuestMenu();

  // Fishing
  UPROPERTY(Replicated)
  class ARansumBobber *CurrentBobber;

  UFUNCTION(BlueprintCallable, Category = "Fishing")
  void TryFishing();

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_StartFishing();

  UFUNCTION(Server, Reliable, WithValidation)
  void Server_StopFishing();

  /** Toggle between First and Third Person Cameras */
  UFUNCTION(Exec, BlueprintCallable, Category = "Camera")
  void ToggleCamera();
};
