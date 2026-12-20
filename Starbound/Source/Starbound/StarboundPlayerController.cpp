#include "StarboundPlayerController.h"

#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "StarboundNPC.h"
#include "StarboundSpaceship.h"

void AStarboundPlayerController::BeginPlay()
{
    Super::BeginPlay();

    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
}

void AStarboundPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    check(InputComponent);

    InputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AStarboundPlayerController::Interact);
}

void AStarboundPlayerController::Interact()
{
    if (AStarboundSpaceship* Ship = Cast<AStarboundSpaceship>(GetPawn()))
    {
        APawn* FootPawn = OnFootPawn.Get();
        const FVector ExitLocation = Ship->GetActorLocation() + FVector(-250.0f, 0.0f, 100.0f);
        UnPossess();

        if (FootPawn)
        {
            FootPawn->SetActorLocation(ExitLocation);
            Possess(FootPawn);
        }
        return;
    }

    APawn* PlayerPawn = GetPawn();
    if (!PlayerPawn || !GetWorld())
    {
        return;
    }

    const FVector PlayerLocation = PlayerPawn->GetActorLocation();

    for (TActorIterator<AStarboundNPC> It(GetWorld()); It; ++It)
    {
        AStarboundNPC* NPC = *It;
        if (PlayerLocation.DistSquared(NPC->GetActorLocation()) <= 500.0f * 500.0f)
        {
            NPC->InteractWithPlayer();
            return;
        }
    }

    for (TActorIterator<AStarboundSpaceship> It(GetWorld()); It; ++It)
    {
        AStarboundSpaceship* Ship = *It;
        if (PlayerLocation.DistSquared(Ship->GetActorLocation()) <= 600.0f * 600.0f)
        {
            OnFootPawn = PlayerPawn;
            Possess(Ship);
            return;
        }
    }
}
