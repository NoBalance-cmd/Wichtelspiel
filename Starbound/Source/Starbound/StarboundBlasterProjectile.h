#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StarboundBlasterProjectile.generated.h"

UCLASS()
class STARBOUND_API AStarboundBlasterProjectile : public AActor
{
    GENERATED_BODY()

public:
    AStarboundBlasterProjectile();

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Projectile")
    class UProjectileMovementComponent* ProjectileMovement;

private:
    UPROPERTY(VisibleAnywhere, Category = "Collision")
    class USphereComponent* CollisionComponent;

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, FVector NormalImpulse, const FHitResult& Hit);
};
