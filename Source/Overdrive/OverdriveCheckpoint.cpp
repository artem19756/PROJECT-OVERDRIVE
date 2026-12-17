#include "OverdriveCheckpoint.h"
#include "Components/BoxComponent.h"
#include "Components/BillboardComponent.h"
#include "GameFramework/Pawn.h"

AOverdriveCheckpoint::AOverdriveCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->SetBoxExtent(FVector(180.0f, 180.0f, 120.0f));
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionObjectType(ECC_WorldDynamic);
    Trigger->SetCollisionResponseToAllChannels(ECR_Ignore);
    Trigger->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    EditorIcon = CreateDefaultSubobject<UBillboardComponent>(TEXT("EditorIcon"));
    EditorIcon->SetupAttachment(Trigger);
}

void AOverdriveCheckpoint::BeginPlay()
{
    Super::BeginPlay();
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &AOverdriveCheckpoint::HandleOverlap);
}

void AOverdriveCheckpoint::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bWasTriggered && bTriggerOnce) return;
    if (!OtherActor || !OtherActor->IsA(APawn::StaticClass())) return;

    bWasTriggered = true;
    OnCheckpointReached.Broadcast(CheckpointId, OtherActor);
}