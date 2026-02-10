#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "RansumBTTask_Attack.generated.h"

/**
 * Task to command the pawn to attack the target
 */
UCLASS()
class RANSUM_API URansumBTTask_Attack : public UBTTaskNode
{
	GENERATED_BODY()
	
public:
    URansumBTTask_Attack();

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
