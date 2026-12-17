#include "OverdriveCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"

AOverdriveCharacter::AOverdriveCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 0.0f, 540.0f);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    GetCharacterMovement()->JumpZVelocity = 500.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AOverdriveCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AOverdriveCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ProcessTouchInput();
}

void AOverdriveCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AOverdriveCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AOverdriveCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AOverdriveCharacter::LookHorizontal(float Value)
{
    AddControllerYawInput(Value);
}

void AOverdriveCharacter::LookVertical(float Value)
{
    AddControllerPitchInput(Value);
}

void AOverdriveCharacter::ProcessTouchInput()
{
    if (!GEngine || !GEngine->GameViewport || !Controller)
    {
        return;
    }

    FVector2D Touch;
    bool bPressed = false;
    for (int32 Finger = 0; Finger < 2; ++Finger)
    {
        if (GEngine->GameViewport->GetGameViewport()->GetMousePosition(Touch))
        {
            // Touch is read through the platform input layer in the packaged mobile build.
            break;
        }
    }

    // Touch bindings are intentionally left for the project's Enhanced Input / UMG setup.
    // This method is a safe extension point and does not assume a specific screen resolution.
    (void)Touch;
    (void)bPressed;
}