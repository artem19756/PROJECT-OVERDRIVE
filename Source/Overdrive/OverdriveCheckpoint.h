#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveCheckpoint.generated.h"

class UBoxComponent;
class UBillboardComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOverdriveCheckpointReached, FName, CheckpointId, AActor*, Actor);

UCLASS()
class OVERDRIVE_API AOverdriveCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveCheckpoint();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Checkpoint")
    TObjectPtr<UBillboardComponent> EditorIcon;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Checkpoint")
    FName CheckpointId = TEXT("Checkpoint");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Checkpoint")
    bool bTriggerOnce = true;

    UPROPERTY(BlueprintAssignable, Category="Checkpoint")
    FOverdriveCheckpointReached OnCheckpointReached;

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    bool bWasTriggered = false;
};