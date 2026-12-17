#include "OverdriveMissionTrigger.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "EngineUtils.h"
#include "OverdriveMissionManager.h"

AOverdriveMissionTrigger::AOverdriveMissionTrigger()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(220.0f, 220.0f, 150.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AOverdriveMissionTrigger::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AOverdriveMissionTrigger::HandleOverlap);
}

void AOverdriveMissionTrigger::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bTriggered && bTriggerOnce) return;
    if (!OtherActor || !OtherActor->IsA(APawn::StaticClass())) return;

    for (TActorIterator<AOverdriveMissionManager> It(GetWorld()); It; ++It)
    {
        if (It->StartMission(MissionId))
        {
            bTriggered = true;
            OnMissionStarted.Broadcast(MissionId);
            return;
        }
    }
}