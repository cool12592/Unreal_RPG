#include "WizardBossEnemy.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Kismet/KismetMathLibrary.h"
#include "PlayerCharacter.h"
#include "Components/WidgetComponent.h"
#include "MyMatineeCameraShake.h"

AWizardBossEnemy::AWizardBossEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
	bTurnDuringAttacking = true;
	bIsBoss = true;
	MyDamage = 15.f;
	MaxHP = 120.f;
	UsedSkillNumArray.Init(0, 5);
}

void AWizardBossEnemy::BeginPlay()
{
	Super::BeginPlay();
	DetectRange = 10000.f;
	AttackRange = 1500.F;
	TrackToRange = 500.F;

	HP = MaxHP;
	AttackCoolTime = 2.f;
	TargetPlayer = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	TurnSpeed = 4.f;
}

void AWizardBossEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RunCoolTime(DeltaTime);
	RotationArroundToPlayer();
	Move();
}

void AWizardBossEnemy::Attack()
{
	if (bIsAttacking) 
		return;

	GetCharacterMovement()->StopMovementImmediately();
	HitCount = 0;
	bIsAttacking = true;
	AttackCoolTime = 3.f;

	SelectSkill();
}

void AWizardBossEnemy::PlaySkill1()
{
	bRotationArroundToPlayer = true;

	int rnd = FMath::RandRange(1, 2);
	if (rnd == 1)
		PlayAnimMontage(LDodgeAnim, 1.f);
	else
		PlayAnimMontage(RDodgeAnim, 1.f);
}

void AWizardBossEnemy::PlaySkill2()
{
	PlayAnimMontage(AttackAnim2, 1.f);
}

void AWizardBossEnemy::PlaySkill3()
{
	PlayAnimMontage(AttackAnim3, 1.f);
}

void AWizardBossEnemy::PlaySkill4()
{
	bTurnDuringAttacking = false;//기모을동안
	bRotationArroundToPlayer = false;
	PlayAnimMontage(AttackAnim4, 1.f);
}

void AWizardBossEnemy::PlayUltimateSkill()
{
	UltimateCool = 30.f;
	PlayAnimMontage(AttackAnim3, 1.f);
}

void AWizardBossEnemy::ApplyDamage()
{
	float attackRange = 350.f;
	float attackRadius = 350.f;
	TArray<FHitResult> HitResults;

	bool bResult = SweepTrace(
		GetActorLocation(),
		GetActorLocation() + GetActorForwardVector() * attackRange,
		attackRadius,
		HitResults);

	if (!bResult)
		return;
	
	for (const FHitResult& HitResult : HitResults)
	{
		APlayerCharacter* player = Cast<APlayerCharacter>(HitResult.Actor);
		if (player)
		{
			player->MyTakeDamage2(MyDamage, HitedState::knock, 0.f, GetActorForwardVector() * 1500.f + GetActorUpVector() * 500.f);
			return;
		}
	}
}

void AWizardBossEnemy::MyTakeDamage(AActor* attacker, float damage, EnemyHitedState hit, float hitedTime_, FVector launchVec)
{
	if (HP <= 0)
		return;

	PlayBossHitEffects();

	HP -= damage;
	HitCount++;

	if (HPBarWidget)
	{
		ChangeHPUi();
	}

	bIsAttacking = true; //동작못하게

	if (HP <= 0)
	{
		Die();
	}
	else
	{
		PlayHitedAnim();
	}
}

void AWizardBossEnemy::RotationArroundToPlayer()
{
	if (!bRotationArroundToPlayer)
		return;

	ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!PlayerChar)
		return;

	FVector startLoc = GetActorLocation();      // 발사 지점
	FVector targetLoc = PlayerChar->GetActorLocation();  // 타겟 지점.
	FRotator TargetRot = UKismetMathLibrary::FindLookAtRotation(startLoc, targetLoc);
	FRotator InterpRot = FMath::RInterpTo(GetActorRotation(), TargetRot, GetWorld()->GetDeltaSeconds(), 10.f);

	SetActorRotation(FRotator(GetActorRotation().Pitch, InterpRot.Yaw, GetActorRotation().Roll));
}

void AWizardBossEnemy::PerformNextCombo()
{
	if (CurSelectSkillNum <= 2)
		PlayAnimMontage(AttackAnim1, 1.f);
	else if (CurSelectSkillNum <= 4)
		PlaySkill2();
	else if (CurSelectSkillNum <= 6)
		PlaySkill3();
	else if (CurSelectSkillNum <= 8)
		PlaySkill4();
	else if (CurSelectSkillNum <= 10)
		PlayUltimateSkill();
}

void AWizardBossEnemy::Move()
{
	if (!bIsAttacking && TargetPlayer && TargetPlayer->GetDistanceTo(this) > AttackRange)
	{
		FVector lookVector = TargetPlayer->GetActorLocation() - GetActorLocation();
		lookVector.Z = 0.0f; //rotator말고 위치의z임
		LaunchCharacter(lookVector.GetSafeNormal() * 1300.f, true, true);
		FRotator TargetRot = FRotationMatrix::MakeFromX(lookVector).Rotator();
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRot, GetWorld()->GetDeltaSeconds(), 5.F));

		if (bIsMoving == false)
		{
			bIsMoving = true;
			PlayMoveAnim();
		}
	}
	else
	{
		if (bIsMoving == true)
		{
			bIsMoving = false;
			PlayMoveAnim();
		}
	}
}

void AWizardBossEnemy::SelectSkill()
{
	TArray<int32> UltimateSkills = { 9, 10 };
	const int32 MaxUsedSkillCount = 5;
	TArray<int32> SkillPool;

	// 후보 스킬 만들기
	for (int32 i = 1; i <= 10; ++i)
	{
		const bool bIsUltimate = UltimateSkills.Contains(i);
		const bool bUsedRecently = UsedSkillNumArray.Contains(i);
		const bool bUltimateOnCooldown = bIsUltimate && UltimateCool > 0.f;

		if (!bUsedRecently && !bUltimateOnCooldown)
		{
			SkillPool.Add(i);
		}
	}

	if (SkillPool.Num() > 0)
	{
		// 사용할 수 있는 후보 중에서 랜덤 선택
		const int32 RandomIndex = FMath::RandRange(0, SkillPool.Num() - 1);
		CurSelectSkillNum = SkillPool[RandomIndex];
	}
	else
	{
		// 예외 상황: 선택할 수 있는 스킬이 없다
		// 그냥 랜덤하게 하나 고름 (쿨 무시)
		CurSelectSkillNum = FMath::RandRange(1, 10);
	}

	//최근 스킬 갱신
	UsedSkillNumArray.Insert(CurSelectSkillNum, 0);
	if (UsedSkillNumArray.Num() > MaxUsedSkillCount)
	{
		UsedSkillNumArray.Pop(); // 오래된 것 제거
	}

	ActSkill();
}

void AWizardBossEnemy::ActSkill()
{
	if (CurSelectSkillNum <= 2)
	{
		PlaySkill1();
	}
	else
	{
		int rnd = FMath::RandRange(1, 3);
		if (rnd == 1)
		{
			bRotationArroundToPlayer = true;
			PlayAnimMontage(LDodgeAnim, 1.f);
		}
		else if (rnd == 2)
		{
			bRotationArroundToPlayer = true;
			PlayAnimMontage(RDodgeAnim, 1.f);
		}
		else
		{
			if (CurSelectSkillNum <= 4)
				PlaySkill2();
			else if (CurSelectSkillNum <= 6)
				PlaySkill3();
			else if (CurSelectSkillNum <= 8)
				PlaySkill4();
			else if (CurSelectSkillNum <= 10)
				PlayUltimateSkill();
		}
	}
}

void AWizardBossEnemy::Die()
{
	bTurnDuringAttacking = false;
	bRotationArroundToPlayer = false;
	GetCharacterMovement()->GravityScale = 1.f;
	GetMesh()->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.3f);

	PlayAnimMontage(DieAnim, 1.f);
	PlayBossDeathCam();
	GetWorld()->GetFirstPlayerController()->ClientPlayCameraShake(UMyMatineeCameraShake::StaticClass(), 5.f, ECameraAnimPlaySpace::CameraLocal);
}

void AWizardBossEnemy::PlayHitedAnim()
{
	int rnd = FMath::RandRange(1, 2);

	if (HitCount >= 2)
	{
		PlayAnimMontage(HitedAnim, 1.0f, FName("4"));
	}
	else
	{
		if (rnd == 1)
			PlayAnimMontage(HitedAnim, 1.0f, FName("1"));
		else
			PlayAnimMontage(HitedAnim, 1.0f, FName("2"));
	}
}

void AWizardBossEnemy::RunCoolTime(float delta)
{
	AttackCoolTime -= delta;
	UltimateCool -= delta;
	ShieldCool -= delta;
}
