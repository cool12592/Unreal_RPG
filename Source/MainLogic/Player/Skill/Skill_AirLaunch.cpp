#include "Skill_AirLaunch.h"
#include "Player_Skill.h"

void USkill_AirLaunch::Init_(APlayerCharacter* player, FSkillData* skillData)
{
	UMyAnimInstance* Anim = Cast<UMyAnimInstance>(player->GetMesh()->GetAnimInstance());
	Anim->OnUpperWindCheck.AddUObject(this, &USkill_AirLaunch::ApplyAirLaunchDamage);
	PlayerSkill->OnResetCount.AddUObject(this, &USkill_AirLaunch::ResetCount);
}

void USkill_AirLaunch::StartSkill()
{
	if (CheckUseSkill() == false)
		return;

	ConsumeSkillResources();

	PlayerSkill->AddLinkedSkillCount();

	OwnerPlayer->SetActorEnableCollision(false);
	OwnerPlayer->GetCharacterMovement()->StopMovementImmediately();
	OwnerPlayer->LaunchCharacter(FVector(0, 0, LaunchPower), false, false);

	OwnerPlayer->PlayAnimMontage(BasicSkillMontage, 1.0f);

	float WaitTime = 1.f;
	GetWorld()->GetTimerManager().SetTimer(CollisionResetHandle, FTimerDelegate::CreateLambda([this]()
		{
			OwnerPlayer->SetActorEnableCollision(true);
		}), WaitTime, false);
}

void USkill_AirLaunch::ResetCount()
{
	AirLaunchCount = 0;
}

void USkill_AirLaunch::ApplyAirLaunchDamage()
{
	static constexpr float AttackRadius = 250.f;
	static constexpr float HitedTime = 3.f;
	static constexpr float LaunchVerticalForce = 1420.f;

	TArray<FHitResult> HitResults;
	FVector start = OwnerPlayer->GetActorLocation();
	FVector end = OwnerPlayer->GetActorLocation() + OwnerPlayer->GetActorForwardVector() * AttackRadius;
	bool bResult = PlayerSkill->SweepTrace(start, end, AttackRadius, HitResults);

	if (bResult)
	{
		for (const FHitResult& HitResult : HitResults)
		{
			ABasicEnemy* enemyActor = Cast<ABasicEnemy>(HitResult.Actor);
			if (enemyActor)
			{
				if (AirLaunchCount == 0)
				{
					enemyActor->GetCharacterMovement()->StopMovementImmediately();
					enemyActor->MyTakeDamage(OwnerPlayer, SkillData->Damage, EnemyHitedState::RightLeft, HitedTime, FVector(0.f, 0.f, LaunchVerticalForce));
				}
				else
					enemyActor->MyTakeDamage(OwnerPlayer, SkillData->Damage, EnemyHitedState::RightLeft, HitedTime);
			}
		}
	}

	PlayerSkill->MyCameraShake(10.f);
	AirLaunchCount++;
}
