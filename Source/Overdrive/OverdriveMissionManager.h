#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveMissionManager.generated.h"

USTRUCT(BlueprintType)
struct FOverdriveMissionObjective
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 RequiredCount = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    int32 CurrentCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    bool bCompleted = false;
};

USTRUCT(BlueprintType)
struct FOverdriveMission
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName MissionId;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Title;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Briefing;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TArray<FOverdriveMissionObjective> Objectives;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 RewardCash = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOverdriveMissionUpdated, const FOverdriveMission&, Mission);

/** Simple mission state tracker. Configure mission data from a Blueprint child or game instance. */
UCLASS()
class OVERDRIVE_API AOverdriveMissionManager : public AActor
{
    GENERATED_BODY()

public:
    AOverdriveMissionManager();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Missions")
    TArray<FOverdriveMission> CampaignMissions;

    UPROPERTY(BlueprintAssignable, Category="OVERDRIVE|Missions")
    FOverdriveMissionUpdated OnMissionUpdated;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Missions")
    bool StartMission(FName MissionId);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Missions")
    bool AddObjectiveProgress(int32 ObjectiveIndex, int32 Amount = 1);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Missions")
    void CompleteCurrentMission();

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Missions")
    bool HasActiveMission() const { return bMissionActive; }

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Missions")
    FOverdriveMission GetCurrentMission() const { return CurrentMission; }

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Missions")
    FName GetCurrentMissionId() const { return bMissionActive ? CurrentMission.MissionId : NAME_None; }

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Missions")
    TArray<int32> GetCurrentObjectiveProgress() const;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Missions")
    bool RestoreMissionState(FName MissionId, const TArray<int32>& Progress, bool bWasActive);

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Missions")
    TArray<FName> GetCompletedMissionIds() const { return CompletedMissionIds; }

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Missions")
    void RestoreCompletedMissionIds(const TArray<FName>& MissionIds);

private:
    UPROPERTY()
    FOverdriveMission CurrentMission;

    bool bMissionActive = false;

    UPROPERTY()
    TArray<FName> CompletedMissionIds;
};