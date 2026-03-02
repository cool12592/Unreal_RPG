#include "WizardBossAnimInstance.h"
#include "Kismet/GameplayStatics.h"
#include "PlayerCharacter.h"
#include "Particles/ParticleSystem.h"
#include "WizardBossEnemy.h"

void UWizardBossAnimInstance::AnimNotify_SpawnProject()
{
    ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!PlayerChar)
        return;

    AActor* owningActor = GetOwningActor();
    FVector LookVector = PlayerChar->GetActorLocation() - owningActor->GetActorLocation();
    LookVector.Z = 0.0f; //rotator말고 위치의z임
    FRotator TargetRot = FRotationMatrix::MakeFromX(LookVector).Rotator();

    FLatentActionInfo LatentInfo;
    LatentInfo.CallbackTarget = this;
    UKismetSystemLibrary::MoveComponentTo(owningActor->GetRootComponent(), owningActor->GetActorLocation(), TargetRot, false, false, 0.2f, true, EMoveComponentAction::Move, LatentInfo);

    FName path = TEXT("Blueprint'/Game/My__/Enemy/Boss2/BossActor/Boss2Project1_BP.Boss2Project1_BP_C'");
    UClass* generatedBP = Cast<UClass>(StaticLoadObject(UClass::StaticClass(), NULL, *path.ToString()));
    if (!generatedBP)
        return;

    FVector SpawnLocation = owningActor->GetActorLocation() + owningActor->GetActorUpVector() * 50.F;
    FRotator SpawnRotation = (PlayerChar->GetActorLocation() - owningActor->GetActorLocation()).Rotation();
    GetWorld()->SpawnActor<AActor>(generatedBP, SpawnLocation, SpawnRotation);
}

void UWizardBossAnimInstance::AnimNotify_Attack2Aura()
{
   // FName path = TEXT("Blueprint'/Game/My__/Enemy/Boss2/BossActor/Aura.Aura_C'");
   // UClass* GeneratedBP = Cast<UClass>(StaticLoadObject(UClass::StaticClass(), NULL, *path.ToString()));

   // FTransform transform = GetOwningActor()->GetTransform();
   //// auto my = Cast<AWizardBossEnemy>(GetOwningActor());

   // aura = GetWorld()->SpawnActor<AActor>(GeneratedBP, GetOwningActor()->GetActorLocation() + GetOwningActor()->GetActorUpVector()*-100.F+ GetOwningActor()->GetActorForwardVector()*-230.f, GetOwningActor()->GetActorRotation());
}

void UWizardBossAnimInstance::AnimNotify_Attack2Tonado()
{
    FName path = TEXT("Blueprint'/Game/My__/Enemy/Boss2/BossActor/veneerTonado_BP.veneerTonado_BP_C'");
    UClass* GeneratedBP = Cast<UClass>(StaticLoadObject(UClass::StaticClass(), NULL, *path.ToString()));
    if (!GeneratedBP)
        return;

    ACharacter* PlayerChar = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!PlayerChar)
        return;

    GetWorld()->SpawnActor<AActor>(GeneratedBP, PlayerChar->GetActorLocation(), FRotator::ZeroRotator);
}

void UWizardBossAnimInstance::AnimNotify_NextAction()
{
    AWizardBossEnemy* OwnerBoss = Cast<AWizardBossEnemy>(GetOwningActor());
    if (OwnerBoss)
        OwnerBoss->PerformNextCombo();
}
