#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "OverdriveGameUserSettings.generated.h"

UENUM(BlueprintType)
enum class EOverdriveQualityPreset : uint8
{
    Auto UMETA(DisplayName="Авто"),
    Low UMETA(DisplayName="Низкое"),
    Medium UMETA(DisplayName="Среднее"),
    High UMETA(DisplayName="Высокое"),
    Ultra UMETA(DisplayName="Ультра")
};

/**
 * Central graphics settings for PROJECT: OVERDRIVE.
 * Can be called from a future UMG settings screen or Blueprint.
 */
UCLASS(Config=GameUserSettings)
class OVERDRIVE_API UOverdriveGameUserSettings : public UGameUserSettings
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void ApplyQualityPreset(EOverdriveQualityPreset Preset);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetTargetFPS(int32 FPS);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetRenderScale(float Percent);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetViewDistanceQuality(int32 Quality);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetShadowQuality(int32 Quality);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetTextureQuality(int32 Quality);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetEffectsQuality(int32 Quality);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void SetAntiAliasingQuality(int32 Quality);

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Graphics")
    void ApplyAndSave();

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Graphics")
    static UOverdriveGameUserSettings* GetOverdriveSettings();

private:
    void ApplyMobileSafeDefaults();
};