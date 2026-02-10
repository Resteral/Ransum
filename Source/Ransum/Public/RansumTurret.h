#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RansumTurret.generated.h"

class UPawnSensingComponent;
class UStaticMeshComponent;

UCLASS()
class RANSUM_API ARansumTurret : public AActor
{
	GENERATED_BODY()
	
public:	
	ARansumTurret();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
    virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

    // Components
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* TurretHeadMesh; // The part that rotates

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UPawnSensingComponent* SensingComp;

    // Config
    UPROPERTY(EditAnywhere, Category = "Turret")
    float FireRate = 0.5f;

    UPROPERTY(EditAnywhere, Category = "Turret")
    float Damage = 15.0f;

    UPROPERTY(EditAnywhere, Category = "Turret")
    float Range = 1500.0f;

    UPROPERTY(Replicated)
    float Health = 100.0f;

    // State
    UPROPERTY()
    AActor* CurrentTarget;

    FTimerHandle FireTimer;

    // Functions
    UFUNCTION()
    void OnSeePawn(APawn* SeenPawn);

    void Fire();
    
    // Owning Player State (to check friends)
    UPROPERTY(Replicated)
    class ARansumPlayerState* OwningPlayerState;

    UPROPERTY(SaveGame)
    FString OwnerPlayerName;
};
