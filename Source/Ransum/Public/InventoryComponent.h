#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InventoryTypes.h"
#include "InventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemAdded, URansumItemData*, Item, int32, Quantity);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RANSUM_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UInventoryComponent();

protected:
	virtual void BeginPlay() override;

public:	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Inventory")
	TArray<FInventoryItem> Items;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 Capacity = 20;

	/** Adds item(s) to inventory. Returns true if fully added. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(URansumItemData* Item, int32 Quantity);

	/** Removes item(s) from inventory. Returns true if successful. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(URansumItemData* Item, int32 Quantity);

	/** Checks if inventory has at least Quantity of Item. */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool HasItem(URansumItemData* Item, int32 Quantity);

	/** Returns total quantity of item in inventory */
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetItemQuantity(URansumItemData* Item);

    /** Removes all items that are flagged as illegal. */
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void RemoveIllegalItems();

    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnItemAdded OnItemAdded;

    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FOnItemAdded OnItemRemoved;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
