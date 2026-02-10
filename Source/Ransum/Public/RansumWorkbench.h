#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumWorkbench.generated.h"

class URansumRecipe;

UCLASS()
class RANSUM_API ARansumWorkbench : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumWorkbench();

    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* MeshComp;

    // Config
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    TArray<URansumRecipe*> AvailableRecipes;

    // Interface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;

protected:
	virtual void BeginPlay() override;

    UFUNCTION(Server, Reliable, WithValidation)
    void Server_CraftItem(class ARansumCharacter* Player, URansumRecipe* Recipe);

};
