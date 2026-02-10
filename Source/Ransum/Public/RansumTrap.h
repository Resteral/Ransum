#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RansumTrap.generated.h"

class UBoxComponent;

UCLASS()
class RANSUM_API ARansumTrap : public AActor
{
	GENERATED_BODY()
	
public:	
	ARansumTrap();

protected:
	virtual void BeginPlay() override;

public:	
    // Components
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* TriggerComp;

    // Config
    UPROPERTY(EditAnywhere, Category = "Trap")
    float TrapDamage = 50.0f;

    UPROPERTY(EditAnywhere, Category = "Trap")
    bool bConsumeOnTrigger = true;

    UPROPERTY(EditAnywhere, Category = "Trap")
    bool bTrapsTarget = false; // Apply movement freeze?

    // Ownership
    UPROPERTY(Replicated)
    class ARansumPlayerState* OwningPlayerState;

    UPROPERTY(SaveGame)
    FString OwnerPlayerName;

    UPROPERTY(EditAnywhere, Replicated, Category = "Trap")
    float Health = 100.0f;

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
