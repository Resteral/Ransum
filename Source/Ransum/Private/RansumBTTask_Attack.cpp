#include "RansumBTTask_Attack.h"
#include "RansumRaiderAIController.h"
#include "RansumCop.h"
#include "BehaviorTree/BlackboardComponent.h"

URansumBTTask_Attack::URansumBTTask_Attack()
{
    NodeName = "Attack Target";
}

EBTNodeResult::Type URansumBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AAIController* AIC = OwnerComp.GetAIOwner();
    if (AIC)
    {
        ARansumCop* Cop = Cast<ARansumCop>(AIC->GetPawn());
        if (Cop)
        {
            UObject* TargetObj = OwnerComp.GetBlackboardComponent()->GetValueAsObject("TargetActor");
            AActor* Target = Cast<AActor>(TargetObj);
            
            if (Target)
            {
                Cop->TryAttack(Target);
                return EBTNodeResult::Succeeded;
            }
        }
    }
    return EBTNodeResult::Failed;
}
