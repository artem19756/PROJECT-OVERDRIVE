#include "OverdriveGameMode.h"
#include "OverdriveCharacter.h"

AOverdriveGameMode::AOverdriveGameMode()
{
    DefaultPawnClass = AOverdriveCharacter::StaticClass();
}