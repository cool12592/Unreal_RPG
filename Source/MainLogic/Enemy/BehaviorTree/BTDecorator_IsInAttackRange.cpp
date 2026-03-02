#include "BTDecorator_IsInAttackRange.h"
#include "MyAIController.h"
#include "PlayerCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BasicEnemy.h"

UBTDecorator_IsInAttackRange::UBTDecorator_IsInAttackRange()
{
    NodeName = TEXT("CanAttack");
}

bool UBTDecorator_IsInAttackRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
    bool bResult = Super::CalculateRawConditionValue(OwnerComp, NodeMemory);

    AAIController* AIOwner = OwnerComp.GetAIOwner();
    if (!AIOwner)
        return false;

    ABasicEnemy* ownerEnemy = Cast<ABasicEnemy>(AIOwner->GetPawn());
    if (ownerEnemy == nullptr)
        return false;

    APlayerCharacter* playerTarget = Cast<APlayerCharacter>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(AMyAIController::TargetKey));
    if (playerTarget == nullptr)
        return false;

    float distance = playerTarget->GetDistanceTo(ownerEnemy);
    ownerEnemy->SetPlayerDistance(distance);
    bResult = (distance <= ownerEnemy->AttackRange);

    if (ownerEnemy->GetAttackCoolTime() > 0) 
        return false;

    return bResult;
}
