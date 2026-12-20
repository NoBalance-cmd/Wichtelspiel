#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StarboundBountyTarget.generated.h"

UCLASS()
class STARBOUND_API AStarboundBountyTarget : public AActor
{
    GENERATED_BODY()

public:
    AStarboundBountyTarget();

    virtual void Tick(float DeltaTime) override;

    void TakeDamage(float Damage);

private:
    float Health = 100.0f;
    bool bIsDead = false;
};
