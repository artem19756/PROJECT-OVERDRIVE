#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OverdriveWalletComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOverdriveCashChanged, int64, NewBalance, int64, Delta);

UCLASS(ClassGroup=(OVERDRIVE), meta=(BlueprintSpawnableComponent))
class OVERDRIVE_API UOverdriveWalletComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOverdriveWalletComponent();

    UPROPERTY(BlueprintAssignable, Category="OVERDRIVE|Economy")
    FOverdriveCashChanged OnCashChanged;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Economy")
    bool AddCash(int64 Amount);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Economy")
    bool SpendCash(int64 Amount);

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Economy")
    int64 GetBalance() const { return Balance; }

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Economy")
    void SetBalance(int64 NewBalance);

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="OVERDRIVE|Economy", meta=(AllowPrivateAccess="true"))
    int64 Balance = 0;
};