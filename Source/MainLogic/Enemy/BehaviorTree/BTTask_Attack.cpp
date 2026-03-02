#include "BTTask_Attack.h"
#include "MyAIController.h"
#include "BasicEnemy.h"

UBTTask_Attack::UBTTask_Attack()
{
    bNotifyTick = true;
}

EBTNodeResult::Type UBTTask_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

    AAIController* AIOwner = OwnerComp.GetAIOwner();
    if (!AIOwner)
        return EBTNodeResult::Failed;

    OwnerEnemy = Cast<ABasicEnemy>(AIOwner->GetPawn());
    if (OwnerEnemy == nullptr)
        return EBTNodeResult::Failed;

    OwnerEnemy->Attack();

    return EBTNodeResult::InProgress;
}

void UBTTask_Attack::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

    if (OwnerEnemy == nullptr)
        return;

    if (OwnerEnemy->IsAttacking() == false || OwnerEnemy->IsHited())
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
}
