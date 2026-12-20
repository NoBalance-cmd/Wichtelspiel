#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "StarboundPlayerController.generated.h"

UCLASS()
class STARBOUND_API AStarboundPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    virtual void SetupInputComponent() override;

protected:
    virtual void BeginPlay() override;

private:
    void Interact();

    TWeakObjectPtr<APawn> OnFootPawn;
};
