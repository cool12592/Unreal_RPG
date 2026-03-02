#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Soul.generated.h"

UCLASS()
class NOTEBOOK_API ASoul : public AActor
{
	GENERATED_BODY()
	
public:	
	ASoul();

	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintCallable)
	void ReadySoul(int Gold_, AActor* target_);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Gold = 50;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsReady = false;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	AActor* Target;

	static constexpr float MoveSpeed = 100.f;
	static constexpr float MaxZDiff = 1000.f;

private:
	FTimerHandle ReadyTimerHandle;

protected:
	virtual void BeginPlay() override;
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
};
