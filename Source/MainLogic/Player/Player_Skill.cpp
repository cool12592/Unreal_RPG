#include "Player_Skill.h"
#include "PlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MyMatineeCameraShake.h"
#include "MyAnimInstance.h"
#include "Skill_Base.h"

UPlayer_Skill::UPlayer_Skill()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UPlayer_Skill::BeginPlay()
{
	Super::BeginPlay();
	myplayer = Cast<APlayerCharacter>(GetOwner());
	checkf(myplayer, TEXT("Ptr is nullptr"));

	PlayerStateComponent = myplayer->FindComponentByClass<UPlayer_State>();
	checkf(PlayerStateComponent, TEXT("Ptr is nullptr"));

	if (!SkillDataTable)
	{
		UE_LOG(LogTemp, Error, TEXT("SkillDataTable is nullptr! Cannot load skill data."));
		return;
	}

	TArray<FName> RowNames = SkillDataTable->GetRowNames();
	static const FString ContextString(TEXT("Fetching Row Data"));

	for (const FName& SkillName : RowNames)
	{
		FSkillData* FoundSkillData = SkillDataTable->FindRow<FSkillData>(SkillName, ContextString);
		if (!FoundSkillData)
		{
			UE_LOG(LogTemp, Error, TEXT("Skill lookup failed! SkillName: %s"), *SkillName.ToString());
			continue;
		}

		if (SkillMapClass.Contains(SkillName) == false)
		{
			UE_LOG(LogTemp, Error, TEXT("Skill not set! SkillName: %s"), *SkillName.ToString());
			continue;
		}

		TSubclassOf<USkill_Base> FoundSkillClass = *SkillMapClass.Find(SkillName);

		USkill_Base* NewSkill = NewObject<USkill_Base>(this, *FoundSkillClass);
		if (NewSkill)
		{
			SkillMapInstance.Add(SkillName, NewSkill);
			NewSkill->Init(myplayer, FoundSkillData);
		}
	}
}

void UPlayer_Skill::StartSkill_Implementation(FName skillName)
{
	Multicast_StartSkill(skillName);
}

void UPlayer_Skill::Multicast_StartSkill_Implementation(FName skillName)
{
	if (SkillMapInstance.Contains(skillName) == false)
		return;

	USkill_Base* skill = *SkillMapInstance.Find(skillName);
	if (skill)
	{
		skill->StartSkill();
	}
}

void UPlayer_Skill::ResetCount()
{
	OnResetCount.Broadcast();
	myplayer->GetCharacterMovement()->GravityScale = 1.f;
	myplayer->Offinvincibility();

	PlayerStateComponent->SetAllStatesChecked(true);

	GetWorld()->GetTimerManager().ClearTimer(WaitHandle);
	GetWorld()->GetTimerManager().SetTimer(WaitHandle, FTimerDelegate::CreateLambda([this]()
	{
		ResetLinkedSkillCount();
	}), 1.f, false);
}

void UPlayer_Skill::AddLinkedSkillCount()
{
	LinkedSkillCount++;
}

bool UPlayer_Skill::IsMaxLinkedSkillCount()
{
	return LinkedSkillCount == LastLinkedSkillCount;
}

void UPlayer_Skill::BlockadeSkill()
{
	for (const TPair<FName, USkill_Base*>& Pair : SkillMapInstance)
	{
		USkill_Base* Skill = Pair.Value;
		if (Skill)
		{
			Skill->SetInfiniteCoolTime();
		}
	}
}

void UPlayer_Skill::ResetLinkedSkillCount()
{
	LinkedSkillCount = 0;
}

void UPlayer_Skill::MyCameraShake(float power)
{
	if (myplayer->GetController() == UGameplayStatics::GetPlayerController(GetWorld(), 0))
		GetWorld()->GetFirstPlayerController()->ClientPlayCameraShake(UMyMatineeCameraShake::StaticClass(), power, ECameraAnimPlaySpace::CameraLocal);
}

bool UPlayer_Skill::SweepTrace(FVector start, FVector end, float radius, TArray<FHitResult>& HitResults)
{
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(myplayer);

	bool bResult = GetWorld()->SweepMultiByChannel(
		HitResults,
		start,
		end,
		FQuat::Identity,
		ECollisionChannel::ECC_GameTraceChannel1,
		FCollisionShape::MakeSphere(radius),
		Params);

	return bResult;
}
