#pragma once

#include "CoreMinimal.h"
#include "RansumItemData.h"
#include "InventoryTypes.generated.h"

/**
 * Struct representing an item stack in an inventory.
 */
USTRUCT(BlueprintType)
struct FInventoryItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	URansumItemData* ItemData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 Quantity = 0;

	bool IsValid() const
	{
		return ItemData != nullptr && Quantity > 0;
	}

	bool operator==(const FInventoryItem& Other) const
	{
		return ItemData == Other.ItemData && Quantity == Other.Quantity;
	}
};
