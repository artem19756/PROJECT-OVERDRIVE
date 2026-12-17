#include "OverdriveVehicle.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/InputComponent.h"

AOverdriveVehicle::AOverdriveVehicle()
{
    PrimaryActorTick.bCanEverTick = true;
    VehicleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleBody"));
    SetRootComponent(VehicleBody);
    VehicleBody->SetSimulatePhysics(true);
    VehicleBody->SetLinearDamping(0.12f);
    VehicleBody->SetAngularDamping(1.8f);

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(VehicleBody);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 170.0f));
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 5.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
}

void AOverdriveVehicle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!VehicleBody || !VehicleBody->IsSimulatingPhysics()) return;

    const float Speed = GetSpeedKmh();
    if (FMath::Abs(ThrottleInput) > KINDA_SMALL_NUMBER && Speed < MaxSpeedKmh)
        VehicleBody->AddForce(GetActorForwardVector() * ThrottleInput * EngineForce);

    if (FMath::Abs(SteeringInput) > KINDA_SMALL_NUMBER && Speed > 3.0f)
    {
        const float Direction = FVector::DotProduct(VehicleBody->GetPhysicsLinearVelocity(), GetActorForwardVector()) >= 0.0f ? 1.0f : -1.0f;
        VehicleBody->AddTorqueInRadians(FVector(0.0f, 0.0f, SteeringInput * SteeringTorque * Direction));
    }
    VehicleBody->SetLinearDamping(bHandbrake ? 2.5f : 0.12f);
}

void AOverdriveVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AOverdriveVehicle::Drive(float Value) { ThrottleInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void AOverdriveVehicle::Steer(float Value) { SteeringInput = FMath::Clamp(Value, -1.0f, 1.0f); }
void AOverdriveVehicle::Handbrake(bool bEnabled) { bHandbrake = bEnabled; }

float AOverdriveVehicle::GetSpeedKmh() const
{
    return VehicleBody ? VehicleBody->GetPhysicsLinearVelocity().Size() * 0.036f : 0.0f;
}

FTransform AOverdriveVehicle::GetExitTransform() const
{
    return FTransform(GetActorRotation(), GetActorLocation() + GetActorTransform().TransformVector(ExitOffset));
}