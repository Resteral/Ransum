#include "RansumRaiderAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "RansumCop.h"

ARansumRaiderAIController::ARansumRaiderAIController()
{
    // Setup generic AI defaults
}

void ARansumRaiderAIController::BeginPlay()
{
    Super::BeginPlay();
}

void ARansumRaiderAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (BehaviorTreeAsset)
    {
        RunBehaviorTree(BehaviorTreeAsset);
    }
}

void ARansumRaiderAIController::SetTargetActor(AActor* NewTarget)
{
    if (GetBlackboardComponent())
    {
        GetBlackboardComponent()->SetValueAsObject("TargetActor", NewTarget);
    }
}
