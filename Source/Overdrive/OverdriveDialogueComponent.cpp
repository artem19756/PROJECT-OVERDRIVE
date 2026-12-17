#include "OverdriveDialogueComponent.h"

UOverdriveDialogueComponent::UOverdriveDialogueComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool UOverdriveDialogueComponent::StartDialogue()
{
    if (Lines.IsEmpty()) return false;
    bActive = true;
    CurrentLine = 0;
    OnLineChanged.Broadcast(CurrentLine, Lines[CurrentLine]);
    return true;
}

void UOverdriveDialogueComponent::AdvanceDialogue()
{
    if (!bActive) return;
    ++CurrentLine;
    if (!Lines.IsValidIndex(CurrentLine))
    {
        StopDialogue();
        return;
    }
    OnLineChanged.Broadcast(CurrentLine, Lines[CurrentLine]);
}

void UOverdriveDialogueComponent::StopDialogue()
{
    if (!bActive) return;
    bActive = false;
    CurrentLine = INDEX_NONE;
    OnDialogueFinished.Broadcast();
}