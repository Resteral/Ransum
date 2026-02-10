#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumContainer.generated.h"

UCLASS()
class RANSUM_API ARansumContainer : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumContainer();

protected:
	virtual void BeginPlay() override;

public:	
    // IInteractableInterface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UInventoryComponent* InventoryComp;
};
