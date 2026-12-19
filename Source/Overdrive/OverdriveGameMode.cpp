#include "OverdriveGameMode.h"
#include "OverdriveCharacter.h"
#include "OverdrivePlayerController.h"
#include "OverdriveCityBlock.h"
#include "EngineUtils.h"

AOverdriveGameMode::AOverdriveGameMode()
{
    DefaultPawnClass = AOverdriveCharacter::StaticClass();
    PlayerControllerClass = AOverdrivePlayerController::StaticClass();
}

void AOverdriveGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (!GetWorld())
    {
        return;
    }

    // Preserve a manually placed city actor and its editor configuration.
    for (TActorIterator<AOverdriveCityBlock> It(GetWorld()); It; ++It)
    {
        return;
    }

    FActorSpawnParameters SpawnParams;
    SpawnParams.Name = TEXT("SanVerona_ProceduralCity");
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AOverdriveCityBlock* City = GetWorld()->SpawnActor<AOverdriveCityBlock>(
        AOverdriveCityBlock::StaticClass(), FTransform::Identity, SpawnParams);

    if (City)
    {
        City->BlockRadius = FMath::Clamp(StartupCityRadius, 1, 8);
        City->BlockSpacing = FMath::Clamp(StartupBlockSpacing, 1200.0f, 5000.0f);
        City->Seed = StartupCitySeed;
        City->DistrictType = EOverdriveDistrictType::Auto;
        City->RerunConstructionScripts();
    }
}
