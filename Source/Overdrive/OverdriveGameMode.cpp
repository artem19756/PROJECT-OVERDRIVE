#include "OverdriveGameMode.h"
#include "OverdriveCharacter.h"
#include "OverdrivePlayerController.h"

AOverdriveGameMode::AOverdriveGameMode()
{
    DefaultPawnClass = AOverdriveCharacter::StaticClass();
    PlayerControllerClass = AOverdrivePlayerController::StaticClass();
}