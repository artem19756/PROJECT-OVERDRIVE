#include "OverdrivePlayerController.h"
#include "OverdriveCharacter.h"
#include "OverdriveVehicle.h"
#include "OverdriveSaveGame.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"

void AOverdrivePlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    for (TActorIterator<AOverdriveCharacter> It(GetWorld()); It; ++It)
        AvailableHeroes.Add(*It);

    if (AOverdriveCharacter* StartingHero = Cast<AOverdriveCharacter>(GetPawn()))
    {
        OnFootCharacter = StartingHero;
        const int32 FoundIndex = AvailableHeroes.IndexOfByKey(StartingHero);
        if (FoundIndex != INDEX_NONE) CurrentHeroIndex = FoundIndex;
    }
}

void AOverdrivePlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->MoveForward(CurrentMoveInput.Y);
        Character->MoveRight(CurrentMoveInput.X);
    }
    if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn()))
    {
        Vehicle->Drive(CurrentThrottle);
        Vehicle->Steer(CurrentSteering);
        Vehicle->Handbrake(bCurrentHandbrake);
    }
}

void AOverdrivePlayerController::SetMoveInput(FVector2D Axis)
{
    CurrentMoveInput = Axis.GetClampedToMaxSize(1.0f);
}

void AOverdrivePlayerController::SetLookInput(FVector2D Axis)
{
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->LookHorizontal(Axis.X);
        Character->LookVertical(Axis.Y);
    }
    else if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn()))
    {
        Vehicle->AddControllerYawInput(Axis.X);
        Vehicle->AddControllerPitchInput(Axis.Y);
    }
}

void AOverdrivePlayerController::SetVehicleInput(float Throttle, float Steering)
{
    CurrentThrottle = FMath::Clamp(Throttle, -1.0f, 1.0f);
    CurrentSteering = FMath::Clamp(Steering, -1.0f, 1.0f);
}

void AOverdrivePlayerController::SetHandbrake(bool bPressed) { bCurrentHandbrake = bPressed; }

void AOverdrivePlayerController::TriggerJump()
{
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn())) Character->Jump();
}

void AOverdrivePlayerController::Interact()
{
    if (CurrentVehicle) ExitVehicle();
    else EnterNearestVehicle();
}

void AOverdrivePlayerController::EnterNearestVehicle()
{
    APawn* CurrentPawn = GetPawn();
    if (!CurrentPawn) return;

    TArray<AActor*> FoundVehicles;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOverdriveVehicle::StaticClass(), FoundVehicles);

    AOverdriveVehicle* BestVehicle = nullptr;
    float BestDistance = 350.0f;
    for (AActor* Actor : FoundVehicles)
    {
        AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(Actor);
        if (!Vehicle || !Vehicle->CanEnter()) continue;
        const float Distance = FVector::Dist(CurrentPawn->GetActorLocation(), Vehicle->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; BestVehicle = Vehicle; }
    }

    AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(CurrentPawn);
    if (BestVehicle && Character)
    {
        OnFootCharacter = Character;
        BestVehicle->SetOccupied(true);
        CurrentVehicle = BestVehicle;
        StopAllInput();
        Possess(BestVehicle);
    }
}

void AOverdrivePlayerController::ExitVehicle()
{
    if (!CurrentVehicle || !OnFootCharacter) return;
    const FTransform ExitTransform = CurrentVehicle->GetExitTransform();
    AOverdriveVehicle* VehicleToLeave = CurrentVehicle;
    CurrentVehicle = nullptr;
    VehicleToLeave->SetOccupied(false);
    StopAllInput();
    OnFootCharacter->SetActorLocation(ExitTransform.GetLocation(), false, nullptr, ETeleportType::TeleportPhysics);
    Possess(OnFootCharacter);
}

void AOverdrivePlayerController::SwitchHero()
{
    if (CurrentVehicle || AvailableHeroes.Num() < 2) return;
    AOverdriveCharacter* CurrentCharacter = Cast<AOverdriveCharacter>(GetPawn());
    if (!CurrentCharacter) return;

    CurrentHeroIndex = (CurrentHeroIndex + 1) % AvailableHeroes.Num();
    AOverdriveCharacter* NextHero = AvailableHeroes[CurrentHeroIndex];
    if (NextHero && NextHero != CurrentCharacter)
    {
        CurrentMoveInput = FVector2D::ZeroVector;
        Possess(NextHero);
        OnFootCharacter = NextHero;
    }
}

bool AOverdrivePlayerController::SaveProgress()
{
    UOverdriveSaveGame* Save = Cast<UOverdriveSaveGame>(UGameplayStatics::CreateSaveGameObject(UOverdriveSaveGame::StaticClass()));
    if (!Save) return false;
    Save->LastCheckpointId = GetPawn() ? GetPawn()->GetName() : TEXT("Start");
    Save->PlayerCash = 0;
    return UGameplayStatics::SaveGameToSlot(Save, TEXT("OverdriveSlot"), 0);
}

bool AOverdrivePlayerController::LoadProgress()
{
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("OverdriveSlot"), 0)) return false;
    UOverdriveSaveGame* Save = Cast<UOverdriveSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("OverdriveSlot"), 0));
    return Save != nullptr;
}

void AOverdrivePlayerController::StopAllInput()
{
    CurrentMoveInput = FVector2D::ZeroVector;
    CurrentThrottle = 0.0f;
    CurrentSteering = 0.0f;
    bCurrentHandbrake = false;
}