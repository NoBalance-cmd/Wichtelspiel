#include "StarboundGameMode.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "StarboundBountyTarget.h"
#include "StarboundCharacter.h"
#include "StarboundNPC.h"
#include "StarboundPlayerController.h"
#include "StarboundSpaceship.h"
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
        SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        SpawnParameters.Name = TEXT("Stage1World");
        World->SpawnActor<AStarboundWorld>(AStarboundWorld::StaticClass(), FTransform::Identity, SpawnParameters);

        SpawnParameters.Name = TEXT("QuartermasterVey");
        World->SpawnActor<AStarboundNPC>(AStarboundNPC::StaticClass(), FVector(300.0f, 0.0f, 0.0f), FRotator::ZeroRotator, SpawnParameters);

        SpawnParameters.Name = TEXT("OutpostShip");
        World->SpawnActor<AStarboundSpaceship>(AStarboundSpaceship::StaticClass(), FVector(0.0f, 600.0f, 100.0f), FRotator::ZeroRotator, SpawnParameters);
    }

    ShowMessage(TEXT("Vareth Prime Outpost: press F near Quartermaster Vey to accept the bounty."));
}

void AStarboundGameMode::HandleNPCInteraction()
{
    if (bBountyCompleted)
    {
        ShowMessage(TEXT("Quartermaster Vey: Contract complete. Payment received."));
        return;
    }

    if (!bBountyAccepted)
    {
        bBountyAccepted = true;

        if (UWorld* World = GetWorld())
        {
            FActorSpawnParameters SpawnParameters;
            SpawnParameters.Name = TEXT("RidgeRaider");
            SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
            World->SpawnActor<AStarboundBountyTarget>(AStarboundBountyTarget::StaticClass(), FVector(1200.0f, 500.0f, 0.0f), FRotator::ZeroRotator, SpawnParameters);
        }

        ShowMessage(TEXT("Quartermaster Vey: Bounty accepted. Eliminate the raider at the eastern ridge. Reward: 2500 Cr."));
        return;
    }

    ShowMessage(TEXT("Quartermaster Vey: The raider is still active."));
}

void AStarboundGameMode::OnBountyTargetKilled()
{
    if (!bBountyAccepted || bBountyCompleted)
    {
        return;
    }

    bBountyCompleted = true;
    Credits += 2500;
    ShowMessage(FString::Printf(TEXT("Bounty complete. +2500 Cr. Balance: %d Cr."), Credits));
}

void AStarboundGameMode::ShowMessage(const FString& Message)
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(INDEX_NONE, 6.0f, FColor::Cyan, Message);
    }
}
