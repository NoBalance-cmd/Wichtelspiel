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
};
