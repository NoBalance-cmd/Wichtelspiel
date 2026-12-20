#include "StarboundGameMode.h"

#include "Engine/World.h"
#include "StarboundCharacter.h"
#include "StarboundPlayerController.h"
#include "StarboundWorld.h"

AStarboundGameMode::AStarboundGameMode()
{
    DefaultPawnClass = AStarboundCharacter::StaticClass();
    PlayerControllerClass = AStarboundPlayerController::StaticClass();
}

void AStarboundGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters SpawnParameters;
        SpawnParameters.Name = TEXT("Stage1World");
        SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<AStarboundWorld>(AStarboundWorld::StaticClass(), FTransform::Identity, SpawnParameters);
    }
}
