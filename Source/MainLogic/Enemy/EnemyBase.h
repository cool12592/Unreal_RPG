#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

UENUM(BlueprintType)
enum class EnemyHitedState : uint8
{
	Normal = 0   UMETA(DisplayName = "Normal"),	
	RightLeft	UMETA(DisplayName = "RightLeft"),
	Right		UMETA(DisplayName = "Right"),
	Left UMETA(DisplayName = "Left"),
	Knock UMETA(DisplayName = "Knock"),
};

UCLASS(Abstract, Blueprintable)
class NOTEBOOK_API AEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyBase();
	
	virtual void Attack() PURE_VIRTUAL(AEnemyBase::Attack, );
	UFUNCTION(BlueprintCallable)
	virtual void MyTakeDamage(AActor* attacker, float damage, EnemyHitedState hit, float hitedTime_ = 0.f, FVector launchVec = FVector(0.f, 0.f, 0.f)) PURE_VIRTUAL(AEnemyBase::MyTakeDamage, );

	UFUNCTION(BlueprintImplementableEvent)
	void ChangeHPUi();

	UFUNCTION(BlueprintCallable)
	void SetState(bool flag);

	// 디텍트 범위 , 추적 범위, 공격범위
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DetectRange = 1200.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TrackToRange = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float AttackRange = 200.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bTurnDuringAttacking = false; //공격중에도 회전하냐

	FORCEINLINE bool IsAttacking() const { return bIsAttacking; }
	FORCEINLINE bool IsHited() const { return bIsHited; }
	FORCEINLINE bool IsBoss() const { return bIsBoss; }
	FORCEINLINE EnemyHitedState GetNowHitedState() const { return NowHitedState; }
	FORCEINLINE float GetAttackCoolTime() const { return AttackCoolTime; }

protected:
	bool SweepTrace(FVector Start, FVector End, float Radius, TArray<FHitResult>& OutHitResults) const;

	UPROPERTY(EditDefaultsOnly, Category = Pawn)
	UAnimMontage* HitedAnim;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = UI)
	class UWidgetComponent* HPBarWidget;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float MyDamage = 5.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float HP = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxHP = 100.f;

	float AttackCoolTime = 0.0f;
	bool bIsAttacking = false;
	bool bIsHited = false;
	bool bIsBoss = false;

	EnemyHitedState NowHitedState = EnemyHitedState::Normal;

	bool bIsRunHitedTime = false;
	bool bIsDie = false;

	float TurnSpeed = 5.0f;
	float HitedTime = 0.0f;
	float HideUITimer = 0.0f;

protected:
	virtual void BeginPlay() override;
};
