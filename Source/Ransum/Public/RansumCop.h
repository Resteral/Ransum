#pragma once

#include "CoreMinimal.h"
#include "RansumCharacter.h"
#include "RansumCop.generated.h"

class UPawnSensingComponent;

UCLASS()
class RANSUM_API ARansumCop : public ARansumCharacter
{
	GENERATED_BODY()

public:
	ARansumCop();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaSeconds) override;

    // AI Components
    UPROPERTY(VisibleAnywhere, Category = "AI")
    class UAIPerceptionComponent* PerceptionComp;

    UPROPERTY(VisibleAnywhere, Category = "AI")
    class UAISenseConfig_Sight* SightConfig;

    UFUNCTION()
    void OnTargetPerceived(AActor* Actor, FAIStimulus Stimulus);

    // RAID LOGIC
    AActor* RaidTarget;
    bool bIsAttacking;

    void SetRaidTarget(AActor* Target);

    // arrest range
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
    float ArrestRange = 200.0f;

    // Logic to arrest player
    void TryArrest(class ARansumCharacter* Player);

    // Attack Logic (called by AI)
    void TryAttack(AActor* Target);

private:
};
