#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RansumBobber.generated.h"

UCLASS()
class RANSUM_API ARansumBobber : public AActor
{
	GENERATED_BODY()
	
public:	
	ARansumBobber();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USphereComponent* CollisionComp;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UProjectileMovementComponent* ProjectileMovement;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComp;

    // State
    UPROPERTY(Replicated)
    bool bIsFloating;

    UPROPERTY(Replicated)
    bool bHasFish;

    class ARansumCharacter* OwningFisher;

    // Functions
    void Initialize(ARansumCharacter* Fisher);
    
    UFUNCTION(NetMulticast, Reliable)
    void Multicast_OnBite(); // Visual cue

protected:
	virtual void BeginPlay() override;

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

    void CheckBite();
    FTimerHandle TimerHandle_Bite;
};
