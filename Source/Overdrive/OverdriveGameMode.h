#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OverdriveGameMode.generated.h"

UCLASS()
class OVERDRIVE_API AOverdriveGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AOverdriveGameMode();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="OVERDRIVE|World", meta=(ClampMin="1", ClampMax="8"))
    int32 StartupCityRadius = 2;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="OVERDRIVE|World", meta=(ClampMin="1200", ClampMax="5000"))
    float StartupBlockSpacing = 1800.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="OVERDRIVE|World")
    int32 StartupCitySeed = 19756;
};
