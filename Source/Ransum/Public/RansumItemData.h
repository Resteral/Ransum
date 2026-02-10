#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "RansumItemData.generated.h"

class UTexture2D;


UENUM(BlueprintType)
enum class EEquipmentSlot : uint8
{
    None,
    Primary,    // Right Hand / Holster
    Secondary,  // Left Hand / Side
    Back,       // Backpack / Big firearm
    Head        // Hat / Mask
};

UENUM(BlueprintType)
enum class EItemUsageType : uint8
{
    Consumption,    // Food/Drug
    Weapon,         // Gun
    Restraint,      // Ziptie
    Tool,           // Lockpick
    Construction    // Furniture/Turret
};

/**
 * DataAsset that defines the static properties of an item.
 */
UCLASS(BlueprintType, Blueprintable)
class RANSUM_API URansumItemData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Name;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	UTexture2D* Icon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	int32 MaxStack = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	float Weight = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	int32 BasePrice = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Legality")
    bool bIsIllegal = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    EItemUsageType UsageType = EItemUsageType::Consumption;

    // --- Equipment ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Equipment")
    EEquipmentSlot EquipmentSlot = EEquipmentSlot::None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Equipment")
    UStaticMesh* EquippedMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Equipment")
    TSubclassOf<AActor> EquipmentActorClass;
    // -----------------

    // --- Weapon Stats ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Weapon")
    bool bIsWeapon = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Weapon")
    float Damage = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Weapon")
    float FireRate = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|Weapon")
    float Range = 5000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|AudioVFX")
    class USoundBase* UseSound;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|AudioVFX")
    class UNiagaraSystem* MuzzleFlashVFX;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|AudioVFX")
    class UNiagaraSystem* ImpactVFX;
    // --------------------

    // --- Furniture ---
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Housing")
    TSubclassOf<AActor> FurnitureActorClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fishing")
    bool bIsFishingRod;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fishing")
    TSubclassOf<class AActor> BobberClass; // Cast to ARansumBobber
    // -----------------
};
