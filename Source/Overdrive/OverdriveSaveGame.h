#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "OverdriveSaveGame.generated.h"

USTRUCT(BlueprintType)
struct FOverdriveSavedSettings
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 GraphicsPreset = 0; // 0 Auto, 1 Low, 2 Medium, 3 High, 4 Ultra

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 TargetFPS = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float ResolutionScale = 75.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MasterVolume = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bSubtitlesEnabled = true;
};

UCLASS()
class OVERDRIVE_API UOverdriveSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int32 SaveVersion = 1;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FString LastCheckpointId;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    TArray<FName> CompletedMissionIds;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    int64 PlayerCash = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FName ActiveMissionId = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    TArray<int32> MissionObjectiveProgress;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    bool bHasActiveMission = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FVector PlayerLocation = FVector::ZeroVector;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FRotator PlayerRotation = FRotator::ZeroRotator;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    bool bHasPlayerTransform = false;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Save")
    FOverdriveSavedSettings Settings;
};