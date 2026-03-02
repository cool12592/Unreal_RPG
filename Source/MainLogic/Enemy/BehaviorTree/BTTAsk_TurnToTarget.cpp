#include "BTTAsk_TurnToTarget.h"
#include "MyAIController.h"
#include "PlayerCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BasicEnemy.h"

UBTTAsk_TurnToTarget::UBTTAsk_TurnToTarget()
{
    NodeName = TEXT("Turn");
    bNotifyTick = true;
}

EBTNodeResult::Type UBTTAsk_TurnToTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    EBTNodeResult::Type Result = Super::ExecuteTask(OwnerComp, NodeMemory);

    AAIController* AIOwner = OwnerComp.GetAIOwner();
    if (!AIOwner)
        return EBTNodeResult::Failed;

    OwnerEnemy = Cast<ABasicEnemy>(AIOwner->GetPawn());
    if (OwnerEnemy == nullptr)
        return EBTNodeResult::Failed;

    APlayerCharacter* playerTarget = Cast<APlayerCharacter>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(AMyAIController::TargetKey));
    if (playerTarget == nullptr)
        return EBTNodeResult::Failed;
  
    if (OwnerEnemy->IsAttacking() == false) //공격전에 도는 회전
    {
        return EBTNodeResult::InProgress;
    }
    else //공격중
    {
        if (OwnerEnemy->bTurnDuringAttacking) //공격중에 돌 수 있는 enemy
        {
            TurnToPlayerTarget(playerTarget);
        }
    }

    // 어차피 공격중에는 isTurnDuringAttacking 아닌애는안하고 맞는애는 PARALLEL에서 비동기적으로 계속동작하니 TICK까지 갈필요없음 
    return EBTNodeResult::Succeeded;

 //생각해보니 TICK한이유가 공격전에 방향맞추려한건데 그것도 그냥 MOVETOCOMPOENTN로 공격전에 하면되겠는데
}

void UBTTAsk_TurnToTarget::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);

    if (OwnerEnemy == nullptr)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
        return;
    }

    APlayerCharacter* playerTarget = Cast<APlayerCharacter>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(AMyAIController::TargetKey));
    if (playerTarget == nullptr)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
        return;
    }

    TurnToPlayerTarget(playerTarget);

    if (OwnerEnemy->GetActorRotation().GetManhattanDistance(TargetRot) <= 10.f)
    {
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    }
}

void UBTTAsk_TurnToTarget::TurnToPlayerTarget(APlayerCharacter* playerTarget)
{
    FVector lookVector = playerTarget->GetActorLocation() - OwnerEnemy->GetActorLocation();
    lookVector.Z = 0.0f; //rotator말고 위치의z임
    TargetRot = FRotationMatrix::MakeFromX(lookVector).Rotator();
    OwnerEnemy->SetActorRotation(FMath::RInterpTo(OwnerEnemy->GetActorRotation(), TargetRot, GetWorld()->GetDeltaSeconds(), 5.F));
}
