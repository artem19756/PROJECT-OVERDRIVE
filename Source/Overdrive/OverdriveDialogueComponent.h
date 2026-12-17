#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OverdriveDialogueComponent.generated.h"

USTRUCT(BlueprintType)
struct FOverdriveDialogueLine
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Speaker;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText Text;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName SpeakerId;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOverdriveDialogueLineChanged, int32, LineIndex, const FOverdriveDialogueLine&, Line);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOverdriveDialogueFinished);

UCLASS(ClassGroup=(OVERDRIVE), meta=(BlueprintSpawnableComponent))
class OVERDRIVE_API UOverdriveDialogueComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UOverdriveDialogueComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="OVERDRIVE|Dialogue")
    TArray<FOverdriveDialogueLine> Lines;

    UPROPERTY(BlueprintAssignable, Category="OVERDRIVE|Dialogue")
    FOverdriveDialogueLineChanged OnLineChanged;

    UPROPERTY(BlueprintAssignable, Category="OVERDRIVE|Dialogue")
    FOverdriveDialogueFinished OnDialogueFinished;

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Dialogue")
    bool StartDialogue();

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Dialogue")
    void AdvanceDialogue();

    UFUNCTION(BlueprintCallable, Category="OVERDRIVE|Dialogue")
    void StopDialogue();

    UFUNCTION(BlueprintPure, Category="OVERDRIVE|Dialogue")
    bool IsDialogueActive() const { return bActive; }

private:
    int32 CurrentLine = INDEX_NONE;
    bool bActive = false;
};