#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveObjectiveTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
struct FHitResult;
class AOverdriveMissionManager;

/** Advances one objective when the player pawn enters this volume. */
UCLASS()
class OVERDRIVE_API AOverdriveObjectiveTrigger : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveObjectiveTrigger();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="OVERDRIVE|Missions")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Missions")
    FName MissionId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Missions", meta=(ClampMin="0"))
    int32 ObjectiveIndex = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Missions", meta=(ClampMin="1"))
    int32 ProgressAmount = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Missions")
    bool bTriggerOnce = true;

private:
    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    bool bTriggered = false;

protected:
    virtual void BeginPlay() override;
};
