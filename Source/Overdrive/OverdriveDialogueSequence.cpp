#include "OverdriveDialogueSequence.h"

AOverdriveDialogueSequence::AOverdriveDialogueSequence()
{
    PrimaryActorTick.bCanEverTick = false;
}

bool AOverdriveDialogueSequence::StartDialogue()
{
    if (Lines.IsEmpty()) return false;
    CurrentLineIndex = 0;
    bActive = true;
    OnLineChanged.Broadcast(CurrentLineIndex, Lines[CurrentLineIndex]);
    return true;
}

bool AOverdriveDialogueSequence::AdvanceDialogue()
{
    if (!bActive) return false;
    ++CurrentLineIndex;
    if (!Lines.IsValidIndex(CurrentLineIndex))
    {
        bActive = false;
        CurrentLineIndex = INDEX_NONE;
        OnDialogueFinished.Broadcast();
        return false;
    }
    OnLineChanged.Broadcast(CurrentLineIndex, Lines[CurrentLineIndex]);
    return true;
}