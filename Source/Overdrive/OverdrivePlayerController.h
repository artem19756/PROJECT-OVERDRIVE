#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OverdrivePlayerController.generated.h"
class AOverdriveCharacter;
class AOverdriveVehicle;
class UOverdriveWalletComponent;
UCLASS()
class OVERDRIVE_API AOverdrivePlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    AOverdrivePlayerController();
    virtual void Tick(float DeltaSeconds) override;
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void SetMoveInput(FVector2D Axis);
    // Delta is incremental finger movement since the previous touch update, not absolute screen coordinates.
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void SetLookInput(FVector2D Delta);
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void SetVehicleInput(float Throttle, float Steering);
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void SetHandbrake(bool bPressed);
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void TriggerJump();
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Interaction") void Interact();
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Characters") void SwitchHero();
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Save") bool SaveProgress();
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Save") bool LoadProgress();
    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Economy") UOverdriveWalletComponent* GetWallet() const { return Wallet; }
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Mobile Input") void StopAllInput();
protected:
    virtual void BeginPlay() override;
private:
    void EnterNearestVehicle();
    void ExitVehicle();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="OVERDRIVE|Economy", meta=(AllowPrivateAccess="true")) TObjectPtr<UOverdriveWalletComponent> Wallet;
    UPROPERTY() TObjectPtr<AOverdriveCharacter> OnFootCharacter;
    UPROPERTY() TObjectPtr<AOverdriveVehicle> CurrentVehicle;
    UPROPERTY() TArray<TObjectPtr<AOverdriveCharacter>> AvailableHeroes;
    int32 CurrentHeroIndex = 0;
    FVector2D CurrentMoveInput = FVector2D::ZeroVector;
    float CurrentThrottle = 0.0f;
    float CurrentSteering = 0.0f;
    bool bCurrentHandbrake = false;
};
