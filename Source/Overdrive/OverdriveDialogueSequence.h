#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OverdriveDialogueSequence.generated.h"

USTRUCT(BlueprintType)
struct FOverdriveDialogueLine
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue") FText Speaker;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue", meta=(MultiLine=true)) FText Text;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOverdriveDialogueLineChanged, int32, LineIndex, const FOverdriveDialogueLine&, Line);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOverdriveDialogueFinished);

UCLASS()
class OVERDRIVE_API AOverdriveDialogueSequence : public AActor
{
    GENERATED_BODY()
public:
    AOverdriveDialogueSequence();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Dialogue") TArray<FOverdriveDialogueLine> Lines;
    UPROPERTY(BlueprintAssignable, Category="Dialogue") FOverdriveDialogueLineChanged OnLineChanged;
    UPROPERTY(BlueprintAssignable, Category="Dialogue") FOverdriveDialogueFinished OnDialogueFinished;
    UFUNCTION(BlueprintCallable, Category="Dialogue") bool StartDialogue();
    UFUNCTION(BlueprintCallable, Category="Dialogue") bool AdvanceDialogue();
    UFUNCTION(BlueprintPure, Category="Dialogue") bool IsDialogueActive() const { return bActive; }
    UFUNCTION(BlueprintPure, Category="Dialogue") int32 GetCurrentLineIndex() const { return CurrentLineIndex; }
private:
    int32 CurrentLineIndex = INDEX_NONE;
    bool bActive = false;
};