#include "Skill_DashAttack.h"
#include "Player_Skill.h"

void USkill_DashAttack::StartSkill()
{
	if (CheckUseSkill() == false)
		return;

	ConsumeSkillResources();

	PlayerSkill->AddLinkedSkillCount();

	OwnerPlayer->PlayAnimMontage(BasicSkillMontage, 1.0f);

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwnerPlayer;
	FVector SpawnLocation = OwnerPlayer->GetActorLocation() + OwnerPlayer->GetActorForwardVector() * 100.f;
	GetWorld()->SpawnActor<AActor>(DashAttach_BP, SpawnLocation, OwnerPlayer->GetActorRotation(), SpawnParams);
}
