#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "RansumRaiderAIController.generated.h"

/**
 * AI Controller for Raiders (Cops/Enemies)
 * Manages Behavior Tree and Blackboard for Raids.
 */
UCLASS()
class RANSUM_API ARansumRaiderAIController : public AAIController
{
	GENERATED_BODY()
	
public:
    ARansumRaiderAIController();

protected:
    virtual void BeginPlay() override;
    virtual void OnPossess(APawn* InPawn) override;

public:
    // Blackboard Keys
    // "TargetActor" - The Property or Player being attacked
    // "State" - Idle, Attacking, Fleeing
    
    UPROPERTY(EditDefaultsOnly, Category = "AI")
    class UBehaviorTree* BehaviorTreeAsset;

    // Helper to set target
    void SetTargetActor(AActor* NewTarget);
};
