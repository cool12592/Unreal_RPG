#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "WizardBossAnimInstance.generated.h"

UCLASS()
class NOTEBOOK_API UWizardBossAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	UFUNCTION()
	void AnimNotify_SpawnProject();
	UFUNCTION()
	void AnimNotify_Attack2Aura();
	UFUNCTION()
	void AnimNotify_Attack2Tonado();

	UFUNCTION()
	void AnimNotify_NextAction();

	UPROPERTY()
	AActor* Aura;
};
