#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "OverdriveVehicle.generated.h"

class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class OVERDRIVE_API AOverdriveVehicle : public APawn
{
    GENERATED_BODY()

public:
    AOverdriveVehicle();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    void Drive(float Value);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    void Steer(float Value);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    void Handbrake(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    float GetSpeedKmh() const;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    bool CanEnter() const { return !bOccupied; }

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    void SetOccupied(bool bNewOccupied) { bOccupied = bNewOccupied; }

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Vehicle")
    FTransform GetExitTransform() const;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Vehicle")
    TObjectPtr<UStaticMeshComponent> VehicleBody;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vehicle|Tuning")
    float EngineForce = 950000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vehicle|Tuning")
    float SteeringTorque = 850000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vehicle|Tuning")
    float MaxSpeedKmh = 180.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Vehicle|Interaction")
    FVector ExitOffset = FVector(-180.0f, 160.0f, 40.0f);

private:
    float ThrottleInput = 0.0f;
    float SteeringInput = 0.0f;
    bool bHandbrake = false;
    bool bOccupied = false;
};