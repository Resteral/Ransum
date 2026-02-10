#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumPlant.generated.h"

UENUM(BlueprintType)
enum class EPlantStage : uint8
{
    Seed,       // Just planted
    Vegetative, // Growing
    Flowering,  // Developing product
    Harvestable // Ready to pick
};

UCLASS()
class RANSUM_API ARansumPlant : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumPlant();

protected:
	virtual void BeginPlay() override;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:	
    // IInteractableInterface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;

    // Growth Logic
    UPROPERTY(ReplicatedUsing = OnRep_CurrentStage, VisibleAnywhere, BlueprintReadOnly, Category = "Plant")
    EPlantStage CurrentStage;

    UFUNCTION()
    void OnRep_CurrentStage();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Plant")
    float GrowthTime = 10.0f; // Seconds per stage for testing

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Plant")
    class URansumItemData* HarvestItem; // What you get

    FTimerHandle GrowthTimerHandle;

    UFUNCTION()
    void AdvanceStage();

    // Visuals (Placeholder meshes for stages)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComp;
};
