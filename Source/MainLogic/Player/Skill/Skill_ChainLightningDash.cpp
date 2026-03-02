#include "Skill_ChainLightningDash.h"

void USkill_ChainLightningDash::StartSkill()
{
	if (CheckUseSkill() == false)
		return;

	ConsumeSkillResources();

	OwnerPlayer->bDashComboCharge = true;
	OwnerPlayer->PlayAnimMontage(BasicSkillMontage, 1.0f);
	OwnerPlayer->Oninvincibility();
	OwnerPlayer->PlayChainLightningDash();
}
