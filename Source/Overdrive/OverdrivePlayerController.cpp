#include "OverdrivePlayerController.h"
#include "OverdriveCharacter.h"
#include "OverdriveVehicle.h"
#include "GameFramework/Pawn.h"

void AOverdrivePlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
}

void AOverdrivePlayerController::SetMoveInput(FVector2D Axis)
{
    CurrentMoveInput = Axis.GetClampedToMaxSize(1.0f);
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->MoveForward(CurrentMoveInput.Y);
        Character->MoveRight(CurrentMoveInput.X);
    }
}

void AOverdrivePlayerController::SetLookInput(FVector2D Axis)
{
    CurrentLookInput = Axis.GetClampedToMaxSize(1.0f);
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->LookHorizontal(CurrentLookInput.X);
        Character->LookVertical(CurrentLookInput.Y);
    }
}

void AOverdrivePlayerController::SetVehicleInput(float Throttle, float Steering)
{
    CurrentThrottle = FMath::Clamp(Throttle, -1.0f, 1.0f);
    CurrentSteering = FMath::Clamp(Steering, -1.0f, 1.0f);
    if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn()))
    {
        Vehicle->Drive(CurrentThrottle);
        Vehicle->Steer(CurrentSteering);
    }
}

void AOverdrivePlayerController::SetHandbrake(bool bPressed)
{
    bCurrentHandbrake = bPressed;
    if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn()))
    {
        Vehicle->Handbrake(bCurrentHandbrake);
    }
}

void AOverdrivePlayerController::TriggerJump()
{
    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->Jump();
    }
}

void AOverdrivePlayerController::StopAllInput()
{
    CurrentMoveInput = FVector2D::ZeroVector;
    CurrentLookInput = FVector2D::ZeroVector;
    CurrentThrottle = 0.0f;
    CurrentSteering = 0.0f;
    bCurrentHandbrake = false;

    if (AOverdriveCharacter* Character = Cast<AOverdriveCharacter>(GetPawn()))
    {
        Character->MoveForward(0.0f);
        Character->MoveRight(0.0f);
    }
    if (AOverdriveVehicle* Vehicle = Cast<AOverdriveVehicle>(GetPawn()))
    {
        Vehicle->Drive(0.0f);
        Vehicle->Steer(0.0f);
        Vehicle->Handbrake(false);
    }
}