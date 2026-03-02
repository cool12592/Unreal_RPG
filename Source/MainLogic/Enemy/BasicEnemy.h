#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBase.h" 
#include "BasicEnemy.generated.h"

UCLASS()
class NOTEBOOK_API ABasicEnemy : public AEnemyBase
{
	GENERATED_BODY()

public:
	ABasicEnemy();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(Server, Reliable)
	virtual void Attack() override;
	UFUNCTION(NetMulticast, Reliable)
	virtual void Attack_Multicast();

	UFUNCTION(BlueprintCallable)
	void ApplyDamage();
	UFUNCTION(BlueprintCallable)
	bool CheckPlayerShield();

	virtual void MyTakeDamage(AActor* attacker, float damage, EnemyHitedState hit, float hitedTime_ = 0.f, FVector launchVec = FVector(0.f, 0.f, 0.f)) override;

	UFUNCTION(BlueprintImplementableEvent)
	void SpawnSoul();

	UFUNCTION(BlueprintImplementableEvent)
	void HideWeapon();

	UFUNCTION(BlueprintCallable)
	float GetPlayerDistance();

	UFUNCTION()
	void SetPlayerDistance(float dist);

	UFUNCTION(BlueprintCallable)
	void StartHolding(float delay);

	UFUNCTION(BlueprintCallable)
	void EndHolding();

	UFUNCTION()
	void StartResetGravityTimer(float time = 1.5f);
	UFUNCTION()
	void ClearGravityTimer();
	UFUNCTION()
	void ResetGravity();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bParryEnabled = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	AActor* AttackedMeTarget = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = Pawn)
	class UParticleSystem* BlockParticle;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = Pawn)
	UAnimMontage* AttackAnim;
	
	UPROPERTY(EditDefaultsOnly, Category = Pawn)
	UAnimMontage* BlockAnim;

	UFUNCTION(BlueprintCallable)
	void ResetCount();
	
	UFUNCTION(BlueprintCallable)
	void StartHitedPause();

	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<class AActor> HoldingRing_BP;

	UPROPERTY(BlueprintReadOnly)
	TSubclassOf<class AActor> Soul_BP;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	int TurnDirection = 0;

	UPROPERTY()
	AActor* HoldingRingActor;
	bool bIsArcher = false;

private:
	void EndHitedPause();
	void ClearHitedTime();
	void TickHitTimer(float delta);
	void TickHideUITimer(float delta);
	void TickAttackCoolTime(float delta);
	void CalculateForward();
	void CalculateHitedState(EnemyHitedState hit);
	
	FVector OldForward;
	FTimerHandle GravityTM;
	FTimerHandle DieTimerHandle;
	FTimerHandle HoldingTimerHandle;
	float PlayerDistance = 0.f;
};
