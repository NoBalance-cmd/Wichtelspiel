#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StarboundNPC.generated.h"

UCLASS()
class STARBOUND_API AStarboundNPC : public AActor
{
    GENERATED_BODY()

public:
    AStarboundNPC();

    void InteractWithPlayer();
};
