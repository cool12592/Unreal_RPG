#include "EnemyBase.h"

AEnemyBase::AEnemyBase()
{
	bReplicates = true;
	SetReplicateMovement(true);
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
}

void AEnemyBase::SetState(bool flag)
{
	bIsAttacking = flag;
	bIsHited = flag;
	NowHitedState = EnemyHitedState::Normal;
}

bool AEnemyBase::SweepTrace(FVector Start, FVector End, float Radius, TArray<FHitResult>& OutHitResults) const
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	return GetWorld()->SweepMultiByChannel(
		OutHitResults,
		Start,
		End,
		FQuat::Identity,
		ECollisionChannel::ECC_GameTraceChannel1,
		FCollisionShape::MakeSphere(Radius),
		Params);
}
