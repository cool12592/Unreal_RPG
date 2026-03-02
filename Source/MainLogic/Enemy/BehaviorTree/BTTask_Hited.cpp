#include "BTTask_Hited.h"
#include "MyAIController.h"
#include "BasicEnemy.h"

UBTTask_Hited::UBTTask_Hited()
{
    bNotifyTick = true;  
}

EBTNodeResult::Type UBTTask_Hited::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

    AAIController* AIOwner = OwnerComp.GetAIOwner();
    if (!AIOwner)
        return EBTNodeResult::Failed;

    OwnerEnemy = Cast<ABasicEnemy>(AIOwner->GetPawn());
    if (OwnerEnemy == nullptr)
        return EBTNodeResult::Failed;

    return EBTNodeResult::InProgress;
}

void UBTTask_Hited::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);
  
    if (OwnerEnemy == nullptr)
        return;

    if (OwnerEnemy->IsHited() == false)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
    }
}
