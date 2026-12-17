#include "OverdriveGameUserSettings.h"
#include "Scalability.h"

UOverdriveGameUserSettings* UOverdriveGameUserSettings::GetOverdriveSettings()
{
    return Cast<UOverdriveGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

void UOverdriveGameUserSettings::ApplyMobileSafeDefaults()
{
    // Conservative baseline for mid-range Android devices.
    SetFrameRateLimit(30.0f);
    SetResolutionScaleValueEx(75.0f);

    Scalability::FQualityLevels Levels;
    Levels.SetFromSingleQualityLevel(2);
    Levels.ResolutionQuality = 75.0f;
    Levels.ViewDistanceQuality = 2;
    Levels.AntiAliasingQuality = 2;
    Levels.ShadowQuality = 1;
    Levels.GlobalIlluminationQuality = 0;
    Levels.ReflectionQuality = 0;
    Levels.PostProcessQuality = 1;
    Levels.TextureQuality = 2;
    Levels.EffectsQuality = 1;
    Levels.FoliageQuality = 1;
    Levels.ShadingQuality = 1;
    Scalability::SetQualityLevels(Levels);
}

void UOverdriveGameUserSettings::ApplyQualityPreset(EOverdriveQualityPreset Preset)
{
    if (Preset == EOverdriveQualityPreset::Auto)
    {
        // Safe starting point; later device benchmarking can select a better tier.
        ApplyMobileSafeDefaults();
        ApplyAndSave();
        return;
    }

    int32 Level = 2;
    switch (Preset)
    {
        case EOverdriveQualityPreset::Low: Level = 0; break;
        case EOverdriveQualityPreset::Medium: Level = 1; break;
        case EOverdriveQualityPreset::High: Level = 2; break;
        case EOverdriveQualityPreset::Ultra: Level = 3; break;
        default: Level = 1; break;
    }

    Scalability::FQualityLevels Levels;
    Levels.SetFromSingleQualityLevel(Level);
    Levels.ResolutionQuality = (Preset == EOverdriveQualityPreset::Low) ? 60.0f :
        (Preset == EOverdriveQualityPreset::Medium) ? 75.0f :
        (Preset == EOverdriveQualityPreset::High) ? 90.0f : 100.0f;

    // Keep expensive desktop-only features disabled on mobile.
    if (Preset == EOverdriveQualityPreset::Low || Preset == EOverdriveQualityPreset::Medium)
    {
        Levels.GlobalIlluminationQuality = 0;
        Levels.ReflectionQuality = 0;
    }

    Scalability::SetQualityLevels(Levels);
    SetResolutionScaleValueEx(Levels.ResolutionQuality);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetTargetFPS(int32 FPS)
{
    const int32 SafeFPS = FMath::Clamp(FPS, 30, 60);
    SetFrameRateLimit(static_cast<float>(SafeFPS));
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetRenderScale(float Percent)
{
    SetResolutionScaleValueEx(FMath::Clamp(Percent, 50.0f, 100.0f));
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetViewDistanceQuality(int32 Quality)
{
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.ViewDistanceQuality = FMath::Clamp(Quality, 0, 3);
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetShadowQuality(int32 Quality)
{
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.ShadowQuality = FMath::Clamp(Quality, 0, 3);
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetTextureQuality(int32 Quality)
{
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.TextureQuality = FMath::Clamp(Quality, 0, 3);
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetEffectsQuality(int32 Quality)
{
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.EffectsQuality = FMath::Clamp(Quality, 0, 3);
    Levels.PostProcessQuality = FMath::Clamp(Quality, 0, 3);
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::SetAntiAliasingQuality(int32 Quality)
{
    Scalability::FQualityLevels Levels = Scalability::GetQualityLevels();
    Levels.AntiAliasingQuality = FMath::Clamp(Quality, 0, 3);
    Scalability::SetQualityLevels(Levels);
    ApplyAndSave();
}

void UOverdriveGameUserSettings::ApplyAndSave()
{
    ApplySettings(false);
    SaveSettings();
}