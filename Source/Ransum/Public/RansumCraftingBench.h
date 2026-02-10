#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumCraftingBench.generated.h"

UCLASS()
class RANSUM_API ARansumCraftingBench : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumCraftingBench();

    UPROPERTY(VisibleAnywhere, Category = "Components")
    class UStaticMeshComponent* MeshComp;

    virtual void Interact_Implementation(AActor* Interactor) override;
};
