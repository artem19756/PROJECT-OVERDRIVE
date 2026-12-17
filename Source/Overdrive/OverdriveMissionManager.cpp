#include "OverdriveMissionManager.h"

AOverdriveMissionManager::AOverdriveMissionManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOverdriveMissionManager::StartMission(FName MissionId)
{
    const FOverdriveMission* Found = CampaignMissions.FindByPredicate(
        [MissionId](const FOverdriveMission& Mission) { return Mission.MissionId == MissionId; });

    if (!Found)
    {
        return false;
    }

    CurrentMission = *Found;
    for (FOverdriveMissionObjective& Objective : CurrentMission.Objectives)
    {
        Objective.CurrentCount = 0;
        Objective.bCompleted = false;
    }

    bMissionActive = true;
    OnMissionUpdated.Broadcast(CurrentMission);
    return true;
}

bool AOverdriveMissionManager::AddObjectiveProgress(int32 ObjectiveIndex, int32 Amount)
{
    if (!bMissionActive || !CurrentMission.Objectives.IsValidIndex(ObjectiveIndex) || Amount <= 0)
    {
        return false;
    }

    FOverdriveMissionObjective& Objective = CurrentMission.Objectives[ObjectiveIndex];
    Objective.CurrentCount = FMath::Min(Objective.CurrentCount + Amount, FMath::Max(1, Objective.RequiredCount));
    Objective.bCompleted = Objective.CurrentCount >= FMath::Max(1, Objective.RequiredCount);
    OnMissionUpdated.Broadcast(CurrentMission);
    return true;
}

void AOverdriveMissionManager::CompleteCurrentMission()
{
    if (!bMissionActive)
    {
        return;
    }

    for (const FOverdriveMissionObjective& Objective : CurrentMission.Objectives)
    {
        if (!Objective.bCompleted)
        {
            return;
        }
    }

    bMissionActive = false;
    OnMissionUpdated.Broadcast(CurrentMission);
}