#include "BTDecorator_IsNotHited.h"
#include "MyAIController.h"
#include "BasicEnemy.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTDecorator_IsNotHited::UBTDecorator_IsNotHited()
{
    NodeName = TEXT("NotHited");
}

bool UBTDecorator_IsNotHited::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{
    bool bResult = Super::CalculateRawConditionValue(OwnerComp, NodeMemory);

    AAIController* AIOwner = OwnerComp.GetAIOwner();
    if (!AIOwner)
        return false;

    ABasicEnemy* ownerEnemy = Cast<ABasicEnemy>(AIOwner->GetPawn());
    if (ownerEnemy == nullptr)
        return false;
 
    bResult = !ownerEnemy->IsHited();
    return bResult;
}
