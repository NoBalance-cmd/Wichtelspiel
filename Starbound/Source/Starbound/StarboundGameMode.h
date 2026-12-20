#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "StarboundGameMode.generated.h"

UCLASS()
class STARBOUND_API AStarboundGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AStarboundGameMode();

    virtual void BeginPlay() override;

    void HandleNPCInteraction();
    void OnBountyTargetKilled();
    int32 GetCredits() const { return Credits; }

private:
    void ShowMessage(const FString& Message);

    int32 Credits = 100;
    bool bBountyAccepted = false;
    bool bBountyCompleted = false;
};
