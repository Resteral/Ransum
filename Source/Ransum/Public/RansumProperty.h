#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumProperty.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class RANSUM_API ARansumProperty : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	ARansumProperty();

protected:
	virtual void BeginPlay() override;

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:	
    // Components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Property")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Property")
    UBoxComponent* BoundsComp;

    // Config
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Property")
    int32 Price = 500;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Property")
    FText PropertyName;

    // State
    UPROPERTY(ReplicatedUsing=OnRep_OwnerName, VisibleAnywhere, BlueprintReadOnly, Category = "Property")
    FString OwnerName;

    UFUNCTION()
    void OnRep_OwnerName();

    // Interface
    virtual void Interact_Implementation(AActor* Interactor) override;
    virtual FText GetInteractionPrompt_Implementation() override;

    // Logic
    void TryPurchase(class ARansumCharacter* Buyer);

    // Raid Logic
    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    float CurrentHeat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raid")
    float MaxHeat = 100.0f;

    UPROPERTY(Replicated, VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    float Health = 1000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raid")
    float MaxHealth = 1000.0f;

    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

    UFUNCTION(BlueprintCallable, Category = "Raid")
    void AddHeat(float Amount);

    void TriggerRaid();
    void OnPropertyDestroyed();
};
