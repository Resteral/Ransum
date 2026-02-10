#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumItemData.h"
#include "RansumMerchant.generated.h"

UCLASS()
class RANSUM_API ARansumMerchant : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumMerchant();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ransum|Shop")
    TArray<URansumItemData*> Stock;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    class UStaticMeshComponent* MeshComp;

    // Interface
    // Interface
    virtual void Interact_Implementation(AActor* Interactor) override;
};
