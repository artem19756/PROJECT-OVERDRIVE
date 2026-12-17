#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OverdrivePlayerController.generated.h"

/**
 * UMG-facing input bridge for mobile HUD buttons and touch pads.
 * Build the visual controls in a Widget Blueprint and bind its events to these functions.
 */
UCLASS()
class OVERDRIVE_API AOverdrivePlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void SetMoveInput(FVector2D Axis);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void SetLookInput(FVector2D Axis);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void SetVehicleInput(float Throttle, float Steering);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void SetHandbrake(bool bPressed);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void TriggerJump();

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input")
    void StopAllInput();

protected:
    virtual void BeginPlay() override;

private:
    FVector2D CurrentMoveInput = FVector2D::ZeroVector;
    FVector2D CurrentLookInput = FVector2D::ZeroVector;
    float CurrentThrottle = 0.0f;
    float CurrentSteering = 0.0f;
    bool bCurrentHandbrake = false;
};