#include "OverdrivePlayerController.h"
#include "OverdriveCharacter.h"
#include "OverdriveVehicle.h"
#include "OverdriveSaveGame.h"
#include "OverdriveWalletComponent.h"
#include "OverdriveMissionManager.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
AOverdrivePlayerController::AOverdrivePlayerController()
{
    Wallet = CreateDefaultSubobject<UOverdriveWalletComponent>(TEXT("PlayerWallet"));
}

void AOverdrivePlayerController::BeginPlay()
{
    Super::BeginPlay(); bShowMouseCursor = false;
    for (TActorIterator<AOverdriveCharacter> It(GetWorld()); It; ++It) AvailableHeroes.Add(*It);
    if (AOverdriveCharacter* Hero = Cast<AOverdriveCharacter>(GetPawn())) {
        OnFootCharacter = Hero; const int32 Index = AvailableHeroes.IndexOfByKey(Hero);
        if (Index != INDEX_NONE) CurrentHeroIndex = Index;
    }
}
void AOverdrivePlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn())) {
        Character->MoveForward(CurrentMoveInput.Y); Character->MoveRight(CurrentMoveInput.X);
    }
    if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn())) {
        Vehicle->Drive(CurrentThrottle); Vehicle->Steer(CurrentSteering); Vehicle->Handbrake(bCurrentHandbrake);
    }
}
void AOverdrivePlayerController::SetMoveInput(FVector2D Axis) { CurrentMoveInput = Axis.GetClampedToMaxSize(1.0f); }
void AOverdrivePlayerController::SetLookInput(FVector2D Delta)
{
    constexpr float Sensitivity = 0.65f;
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn())) {
        Character->LookHorizontal(Delta.X * Sensitivity); Character->LookVertical(-Delta.Y * Sensitivity);
    } else if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn())) {
        Vehicle->AddControllerYawInput(Delta.X * Sensitivity); Vehicle->AddControllerPitchInput(-Delta.Y * Sensitivity);
    }
}
void AOverdrivePlayerController::SetVehicleInput(float Throttle, float Steering) { CurrentThrottle = FMath::Clamp(Throttle,-1.0f,1.0f); CurrentSteering = FMath::Clamp(Steering,-1.0f,1.0f); }
void AOverdrivePlayerController::SetHandbrake(bool bPressed) { bCurrentHandbrake = bPressed; }
void AOverdrivePlayerController::TriggerJump() { if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn())) Character->Jump(); }
void AOverdrivePlayerController::Interact() { if (CurrentVehicle) ExitVehicle(); else EnterNearestVehicle(); }
void AOverdrivePlayerController::EnterNearestVehicle()
{
    APawn* Pawn = GetPawn(); if (!Pawn) return;
    TArray<AActor*> Actors; UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOverdriveVehicle::StaticClass(), Actors);
    AOverdriveVehicle* Best = nullptr; float BestDistance = 350.0f;
    for (AActor* Actor : Actors) {
        AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(Actor); if (!Vehicle || !Vehicle->CanEnter()) continue;
        const float Distance = FVector::Dist(Pawn->GetActorLocation(), Vehicle->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; Best = Vehicle; }
    }
    AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(Pawn);
    if (Best && Character) { OnFootCharacter = Character; Best->SetOccupied(true); CurrentVehicle = Best; StopAllInput(); Possess(Best); }
}
void AOverdrivePlayerController::ExitVehicle()
{
    if (!CurrentVehicle || !OnFootCharacter) return;
    const FTransform Exit = CurrentVehicle->GetExitTransform(); AOverdriveVehicle* Leaving = CurrentVehicle;
    CurrentVehicle = nullptr; Leaving->SetOccupied(false); StopAllInput();
    OnFootCharacter->SetActorLocation(Exit.GetLocation(), false, nullptr, ETeleportType::TeleportPhysics); Possess(OnFootCharacter);
}
void AOverdrivePlayerController::SwitchHero()
{
    if (CurrentVehicle || AvailableHeroes.Num() < 2) return;
    AOverdriveCharacter* Current = Cast<AOverdriveCharacter>(GetPawn()); if (!Current) return;
    for (int32 Offset=1; Offset<=AvailableHeroes.Num(); ++Offset) {
        const int32 Index=(CurrentHeroIndex+Offset)%AvailableHeroes.Num(); AOverdriveCharacter* Candidate=AvailableHeroes[Index];
        if (!IsValid(Candidate) || Candidate==Current) continue;
        CurrentHeroIndex=Index; CurrentMoveInput=FVector2D::ZeroVector; Possess(Candidate); OnFootCharacter=Candidate; return;
    }
}
bool AOverdrivePlayerController::SaveProgress()
{
    UOverdriveSaveGame* Save = Cast<UOverdriveSaveGame>(
        UGameplayStatics::CreateSaveGameObject(UOverdriveSaveGame::StaticClass()));
    if (!Save) return false;

    if (APawn* Pawn = GetPawn())
    {
        Save->LastCheckpointId = TEXT("ManualSave");
        Save->PlayerLocation = Pawn->GetActorLocation();
        Save->PlayerRotation = Pawn->GetActorRotation();
        Save->bHasPlayerTransform = true;
    }
    Save->PlayerCash = Wallet ? Wallet->GetBalance() : 0;
    for (TActorIterator<AOverdriveMissionManager> It(GetWorld()); It; ++It)
    {
        AOverdriveMissionManager* Missions = *It;
        if (!IsValid(Missions)) continue;
        Save->ActiveMissionId = Missions->GetCurrentMissionId();
        Save->bHasActiveMission = Missions->HasActiveMission();
        Save->MissionObjectiveProgress = Missions->GetCurrentObjectiveProgress();
        Save->CompletedMissionIds = Missions->GetCompletedMissionIds();
        break;
    }
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("OverdriveSlot"), 0);
}

bool AOverdrivePlayerController::LoadProgress()
{
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("OverdriveSlot"), 0)) return false;
    UOverdriveSaveGame* Save = Cast<UOverdriveSaveGame>(
        UGameplayStatics::LoadGameFromSlot(TEXT("OverdriveSlot"), 0));
    if (!Save) return false;

    if (Wallet) Wallet->SetBalance(Save->PlayerCash);
    if (APawn* Pawn = GetPawn(); Pawn && Save->bHasPlayerTransform)
    {
        Pawn->SetActorLocationAndRotation(Save->PlayerLocation, Save->PlayerRotation,
            false, nullptr, ETeleportType::TeleportPhysics);
    }
    for (TActorIterator<AOverdriveMissionManager> It(GetWorld()); It; ++It)
    {
        AOverdriveMissionManager* Missions = *It;
        if (!IsValid(Missions)) continue;
        Missions->RestoreCompletedMissionIds(Save->CompletedMissionIds);
        Missions->RestoreMissionState(Save->ActiveMissionId, Save->MissionObjectiveProgress, Save->bHasActiveMission);
        break;
    }
    return true;
}
void AOverdrivePlayerController::StopAllInput() { CurrentMoveInput=FVector2D::ZeroVector; CurrentThrottle=0.0f; CurrentSteering=0.0f; bCurrentHandbrake=false; }
