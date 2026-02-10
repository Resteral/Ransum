#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumLootContainer.generated.h"

class UInventoryComponent;
class UStaticMeshComponent;

UCLASS()
class RANSUM_API ARansumLootContainer : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumLootContainer();

protected:
	virtual void BeginPlay() override;

public:	
    // Components
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UInventoryComponent* InventoryComponent;

    // Interface
    virtual void Interact_Implementation(AActor* Interactor) override;

    // Auto-destroy if empty?
    UFUNCTION()
    void OnInventoryUpdated(URansumItemData* Item, int32 Quantity);
};
