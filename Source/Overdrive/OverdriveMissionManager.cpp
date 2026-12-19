#include "OverdriveMissionManager.h"
#include "OverdriveWalletComponent.h"
#include "OverdrivePlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"

namespace
{
    FOverdriveMission MakeMission(FName Id, const TCHAR* Title, const TCHAR* Briefing,
        const TCHAR* ObjectiveA, const TCHAR* ObjectiveB, int32 Reward)
    {
        FOverdriveMission Mission;
        Mission.MissionId = Id;
        Mission.Title = FText::FromString(Title);
        Mission.Briefing = FText::FromString(Briefing);
        Mission.RewardCash = Reward;
        FOverdriveMissionObjective First;
        First.Description = FText::FromString(ObjectiveA);
        Mission.Objectives.Add(First);
        FOverdriveMissionObjective Second;
        Second.Description = FText::FromString(ObjectiveB);
        Mission.Objectives.Add(Second);
        return Mission;
    }

    void AutoSavePlayerProgress(const UObject* WorldContextObject)
    {
        AOverdrivePlayerController* PC = Cast<AOverdrivePlayerController>(
            UGameplayStatics::GetPlayerController(WorldContextObject, 0));
        if (PC) PC->SaveProgress();
    }
}

AOverdriveMissionManager::AOverdriveMissionManager()
{
    PrimaryActorTick.bCanEverTick = false;
    CampaignMissions = {
        MakeMission(TEXT("M01_LastRide"), TEXT("Последний рейс"), TEXT("Алекс берётся за последнюю ночную поездку."), TEXT("Добраться до точки встречи"), TEXT("Поговорить с заказчиком"), 500),
        MakeMission(TEXT("M02_FirstDay"), TEXT("Первый день"), TEXT("Алекс пытается начать заново в Сан-Вероне."), TEXT("Осмотреть район"), TEXT("Найти безопасное место"), 600),
        MakeMission(TEXT("M03_OldEngine"), TEXT("Старый мотор"), TEXT("Маркус просит вернуть в строй старую машину."), TEXT("Добраться до мастерской"), TEXT("Доставить запчасти"), 750),
        MakeMission(TEXT("M04_NicoRecord"), TEXT("Запись Нико"), TEXT("Нико обнаруживает на записи странную встречу."), TEXT("Встретиться с Нико"), TEXT("Посмотреть запись"), 800),
        MakeMission(TEXT("M05_NightRoute"), TEXT("Ночной маршрут"), TEXT("Команда проверяет маршрут через портовый район."), TEXT("Доехать до порта"), TEXT("Вернуться в город"), 900),
        MakeMission(TEXT("M06_PortCall"), TEXT("Звонок из порта"), TEXT("Новая информация связывает порт с городской застройкой."), TEXT("Найти источник звонка"), TEXT("Получить документы"), 1000),
        MakeMission(TEXT("M07_BlindCorner"), TEXT("Слепой поворот"), TEXT("Алекс помогает важному свидетелю."), TEXT("Забрать свидетеля"), TEXT("Доставить его в безопасное место"), 1100),
        MakeMission(TEXT("M08_Workshop"), TEXT("Дело мастерской"), TEXT("Маркус замечает, что за мастерской следят."), TEXT("Проверить мастерскую"), TEXT("Предупредить знакомых"), 1200),
        MakeMission(TEXT("M09_RawFootage"), TEXT("Исходная запись"), TEXT("Нико ищет способ подтвердить подлинность видео."), TEXT("Найти исходный файл"), TEXT("Передать копию союзнику"), 1300),
        MakeMission(TEXT("M10_QuietDistrict"), TEXT("Тихий район"), TEXT("Следы ведут в новый жилой квартал."), TEXT("Исследовать квартал"), TEXT("Найти связь с подрядчиком"), 1400),
        MakeMission(TEXT("M11_TheContract"), TEXT("Контракт"), TEXT("Команда узнаёт, кто получает выгоду от проекта."), TEXT("Встретиться с информатором"), TEXT("Забрать копию контракта"), 1500),
        MakeMission(TEXT("M12_ThePressure"), TEXT("Давление"), TEXT("После находки на героев начинают давить."), TEXT("Добраться до убежища"), TEXT("Сохранить доказательства"), 1600),
        MakeMission(TEXT("M13_ThreeVoices"), TEXT("Три голоса"), TEXT("Трое героев решают, что делать дальше."), TEXT("Собрать команду"), TEXT("Обсудить план"), 1700),
        MakeMission(TEXT("M14_TheChoice"), TEXT("Выбор"), TEXT("Наступает момент принять решение о судьбе доказательств."), TEXT("Добраться до места встречи"), TEXT("Принять решение"), 1800),
        MakeMission(TEXT("M15_LastBroadcast"), TEXT("Последний эфир"), TEXT("Финал зависит от решения команды."), TEXT("Завершить финальную задачу"), TEXT("Покинуть место событий"), 2500)
    };
}

bool AOverdriveMissionManager::StartMission(FName MissionId)
{
    const FOverdriveMission* Found = CampaignMissions.FindByPredicate(
        [MissionId](const FOverdriveMission& Mission) { return Mission.MissionId == MissionId; });
    if (!Found) return false;

    CurrentMission = *Found;
    for (FOverdriveMissionObjective& Objective : CurrentMission.Objectives)
    {
        Objective.CurrentCount = 0;
        Objective.bCompleted = false;
    }
    bMissionActive = true;
    OnMissionUpdated.Broadcast(CurrentMission);
    AutoSavePlayerProgress(this);
    return true;
}

bool AOverdriveMissionManager::AddObjectiveProgress(int32 ObjectiveIndex, int32 Amount)
{
    if (!bMissionActive || !CurrentMission.Objectives.IsValidIndex(ObjectiveIndex) || Amount <= 0) return false;
    FOverdriveMissionObjective& Objective = CurrentMission.Objectives[ObjectiveIndex];
    const int32 Required = FMath::Max(1, Objective.RequiredCount);
    const int64 NewCount = static_cast<int64>(Objective.CurrentCount) + static_cast<int64>(Amount);
    Objective.CurrentCount = static_cast<int32>(FMath::Min<int64>(NewCount, Required));
    Objective.bCompleted = Objective.CurrentCount >= Required;
    OnMissionUpdated.Broadcast(CurrentMission);
    AutoSavePlayerProgress(this);
    return true;
}

void AOverdriveMissionManager::CompleteCurrentMission()
{
    if (!bMissionActive) return;
    for (const FOverdriveMissionObjective& Objective : CurrentMission.Objectives)
        if (!Objective.bCompleted) return;

    // Record completion before paying the reward so repeated calls cannot pay twice.
    CompletedMissionIds.AddUnique(CurrentMission.MissionId);
    bMissionActive = false;
    if (CurrentMission.RewardCash > 0)
    {
        AOverdrivePlayerController* PC = Cast<AOverdrivePlayerController>(
            UGameplayStatics::GetPlayerController(this, 0));
        if (PC && PC->GetWallet())
            PC->GetWallet()->AddCash(CurrentMission.RewardCash);
    }
    OnMissionUpdated.Broadcast(CurrentMission);
    AutoSavePlayerProgress(this);
}


TArray<int32> AOverdriveMissionManager::GetCurrentObjectiveProgress() const
{
    TArray<int32> Progress;
    if (!bMissionActive) return Progress;
    Progress.Reserve(CurrentMission.Objectives.Num());
    for (const FOverdriveMissionObjective& Objective : CurrentMission.Objectives)
        Progress.Add(Objective.CurrentCount);
    return Progress;
}

bool AOverdriveMissionManager::RestoreMissionState(FName MissionId, const TArray<int32>& Progress, bool bWasActive)
{
    if (!bWasActive)
    {
        bMissionActive = false;
        CurrentMission = FOverdriveMission();
        OnMissionUpdated.Broadcast(CurrentMission);
        return true;
    }

    if (!StartMission(MissionId)) return false;
    for (int32 Index = 0; Index < CurrentMission.Objectives.Num(); ++Index)
    {
        FOverdriveMissionObjective& Objective = CurrentMission.Objectives[Index];
        const int32 SavedCount = Progress.IsValidIndex(Index) ? Progress[Index] : 0;
        Objective.CurrentCount = FMath::Clamp(SavedCount, 0, FMath::Max(1, Objective.RequiredCount));
        Objective.bCompleted = Objective.CurrentCount >= FMath::Max(1, Objective.RequiredCount);
    }
    OnMissionUpdated.Broadcast(CurrentMission);
    return true;
}


void AOverdriveMissionManager::RestoreCompletedMissionIds(const TArray<FName>& MissionIds)
{
    CompletedMissionIds.Reset();
    for (const FName MissionId : MissionIds)
    {
        if (!MissionId.IsNone()) CompletedMissionIds.AddUnique(MissionId);
    }
}
