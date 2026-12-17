#include "OverdriveWalletComponent.h"

UOverdriveWalletComponent::UOverdriveWalletComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UOverdriveWalletComponent::AddCash(int64 Amount)
{
    if (Amount <= 0 || Balance > MAX_int64 - Amount) return false;
    Balance += Amount;
    OnCashChanged.Broadcast(Balance, Amount);
    return true;
}

bool UOverdriveWalletComponent::SpendCash(int64 Amount)
{
    if (Amount <= 0 || Balance < Amount) return false;
    Balance -= Amount;
    OnCashChanged.Broadcast(Balance, -Amount);
    return true;
}

void UOverdriveWalletComponent::SetBalance(int64 NewBalance)
{
    const int64 SafeBalance = FMath::Max<int64>(0, NewBalance);
    const int64 Delta = SafeBalance - Balance;
    Balance = SafeBalance;
    if (Delta != 0) OnCashChanged.Broadcast(Balance, Delta);
}