#pragma once

#include "CoreMinimal.h"
#include "Skill_Base.h"
#include "Skill_ChainLightningDash.generated.h"

UCLASS(Blueprintable)
class NOTEBOOK_API USkill_ChainLightningDash : public USkill_Base
{
	GENERATED_BODY()
public:
	virtual void StartSkill() override;
};
