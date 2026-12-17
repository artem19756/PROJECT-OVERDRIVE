#include "OverdriveObjectiveTrigger.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "EngineUtils.h"
#include "OverdriveMissionManager.h"

AOverdriveObjectiveTrigger::AOverdriveObjectiveTrigger()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(220.0f, 220.0f, 150.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AOverdriveObjectiveTrigger::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AOverdriveObjectiveTrigger::HandleOverlap);
}

void AOverdriveObjectiveTrigger::HandleOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (bTriggered && bTriggerOnce) return;
    if (!OtherActor || !OtherActor->IsA(APawn::StaticClass())) return;

    for (TActorIterator<AOverdriveMissionManager> It(GetWorld()); It; ++It)
    {
        AOverdriveMissionManager* Manager = *It;
        if (!Manager || !Manager->HasActiveMission()) continue;

        const FOverdriveMission Current = Manager->GetCurrentMission();
        if (Current.MissionId != MissionId) continue;
        if (!Manager->AddObjectiveProgress(ObjectiveIndex, FMath::Max(1, ProgressAmount))) return;

        bTriggered = true;
        const FOverdriveMission Updated = Manager->GetCurrentMission();
        const bool bAllComplete = Updated.Objectives.Num() > 0 &&
            Updated.Objectives.ContainsByPredicate([](const FOverdriveMissionObjective& Objective)
            {
                return !Objective.bCompleted;
            }) == false;
        if (bAllComplete) Manager->CompleteCurrentMission();
        return;
    }
}
