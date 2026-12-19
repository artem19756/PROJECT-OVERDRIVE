#include "OverdriveGameMode.h"
#include "OverdriveCharacter.h"
#include "OverdrivePlayerController.h"
#include "OverdriveCityBlock.h"
#include "EngineUtils.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"

AOverdriveGameMode::AOverdriveGameMode()
{
    DefaultPawnClass = AOverdriveCharacter::StaticClass();
    PlayerControllerClass = AOverdrivePlayerController::StaticClass();
}

void AOverdriveGameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    bool bHasCity = false;
    for (TActorIterator<AOverdriveCityBlock> It(World); It; ++It)
    {
        bHasCity = true;
        break;
    }
    if (!bHasCity)
    {
        FActorSpawnParameters Params;
        Params.Name = TEXT("SanVerona_ProceduralCity");
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AOverdriveCityBlock* City = World->SpawnActor<AOverdriveCityBlock>(
            AOverdriveCityBlock::StaticClass(), FTransform::Identity, Params);
        if (City)
        {
            City->BlockRadius = FMath::Clamp(StartupCityRadius, 1, 8);
            City->BlockSpacing = FMath::Clamp(StartupBlockSpacing, 1200.0f, 5000.0f);
            City->Seed = StartupCitySeed;
            City->DistrictType = EOverdriveDistrictType::Auto;
            City->RerunConstructionScripts();
        }
    }

    // Supply a readable default outdoor setup when the level has no authored lighting.
    bool bHasSun = false;
    for (TActorIterator<ADirectionalLight> It(World); It; ++It) { bHasSun = true; break; }
    if (!bHasSun)
    {
        ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(
            ADirectionalLight::StaticClass(), FRotator(-42.0f, -32.0f, 0.0f), FActorSpawnParameters());
        if (Sun && Sun->GetLightComponent())
        {
            Sun->GetLightComponent()->SetIntensity(8.0f);
            Sun->GetLightComponent()->SetLightColor(FLinearColor(1.0f, 0.91f, 0.78f));
        }
    }

    bool bHasSky = false;
    for (TActorIterator<ASkyLight> It(World); It; ++It) { bHasSky = true; break; }
    if (!bHasSky)
    {
        ASkyLight* Sky = World->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FTransform::Identity);
        if (Sky && Sky->GetLightComponent())
        {
            Sky->GetLightComponent()->SetIntensity(0.8f);
            Sky->GetLightComponent()->bRealTimeCapture = false;
            Sky->GetLightComponent()->RecaptureSky();
        }
    }

    bool bHasFog = false;
    for (TActorIterator<AExponentialHeightFog> It(World); It; ++It) { bHasFog = true; break; }
    if (!bHasFog)
    {
        AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(
            AExponentialHeightFog::StaticClass(), FTransform::Identity);
        if (Fog && Fog->GetComponent())
        {
            Fog->GetComponent()->SetFogDensity(0.0035f);
            Fog->GetComponent()->SetFogHeightFalloff(0.18f);
            Fog->GetComponent()->SetFogInscatteringColor(FLinearColor(0.56f, 0.66f, 0.78f));
        }
    }
}
