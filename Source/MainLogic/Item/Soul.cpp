#include "Soul.h"
#include "PlayerCharacter.h"

ASoul::ASoul()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASoul::BeginPlay()
{
	Super::BeginPlay();
}

void ASoul::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);

    if (!bIsReady)
        return;

    APlayerCharacter* player = Cast<APlayerCharacter>(OtherActor);
    if (!player)
        return;

    player->AddToGold(Gold);
    bIsReady = false;
    Destroy();
}

void ASoul::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if (!bIsReady) 
        return;

    if (!IsValid(Target)) 
        return;

    // 현재 위치와 타겟 위치 가져오기
    FVector MyLocation = GetActorLocation();
    FVector TargetLocation = Target->GetActorLocation();

    // Z축 거리 차 계산
    float ZDiff = FMath::Abs(TargetLocation.Z - MyLocation.Z);

    if (ZDiff <= MaxZDiff)
    {
        float Alpha = DeltaTime * MoveSpeed;

        FVector NewLocation = FMath::Lerp(MyLocation, TargetLocation, Alpha);

        SetActorLocation(NewLocation);
    }

}

void ASoul::ReadySoul(int Gold_, AActor* target_)
{
	Gold = Gold_; 
	Target = target_;  

	float WaitTime = 0.5f;
	GetWorld()->GetTimerManager().SetTimer(ReadyTimerHandle, FTimerDelegate::CreateLambda([this]()
		{
			bIsReady = true;
		}), WaitTime, false); 

}
