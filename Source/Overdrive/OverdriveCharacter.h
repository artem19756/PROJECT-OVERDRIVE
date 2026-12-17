#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OverdriveCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

/**
 * Basic third-person character.
 * Touch: drag on left half to move, drag on right half to rotate camera.
 * Keyboard/gamepad input can be added in the editor through standard CharacterMovement.
 */
UCLASS()
class OVERDRIVE_API AOverdriveCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AOverdriveCharacter();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Movement")
    void MoveForward(float Value);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Movement")
    void MoveRight(float Value);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Camera")
    void LookHorizontal(float Value);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Camera")
    void LookVertical(float Value);

private:
    void ProcessTouchInput();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera", meta=(AllowPrivateAccess="true"))
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UCameraComponent> FollowCamera;

    FVector2D PreviousTouch = FVector2D::ZeroVector;
    bool bHadTouch = false;
};