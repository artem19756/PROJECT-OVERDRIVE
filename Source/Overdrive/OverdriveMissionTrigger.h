#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveMissionTrigger.generated.h"

class UBoxComponent;
class UPrimitiveComponent;
struct FHitResult;
class AOverdriveMissionManager;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOverdriveMissionStarted, FName, MissionId);

UCLASS()
class OVERDRIVE_API AOverdriveMissionTrigger : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveMissionTrigger();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Mission")
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mission")
    FName MissionId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mission")
    bool bTriggerOnce = true;

    UPROPERTY(BlueprintAssignable, Category="Mission")
    FOverdriveMissionStarted OnMissionStarted;

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
        const FHitResult& SweepResult);

    bool bTriggered = false;
};