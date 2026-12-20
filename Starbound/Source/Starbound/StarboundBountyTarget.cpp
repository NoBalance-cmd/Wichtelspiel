#include "StarboundBountyTarget.h"

#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "StarboundGameMode.h"
#include "UObject/ConstructorHelpers.h"

AStarboundBountyTarget::AStarboundBountyTarget()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    UBoxComponent* HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
    HitBox->SetupAttachment(RootComponent);
    HitBox->SetBoxExtent(FVector(60.0f, 60.0f, 100.0f));
    HitBox->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
    HitBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeAsset.Succeeded())
    {
        UStaticMeshComponent* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
        Body->SetupAttachment(RootComponent);
        Body->SetStaticMesh(CubeAsset.Object);
        Body->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
        Body->SetRelativeScale3D(FVector(0.5f, 0.5f, 1.0f));
        Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    if (SphereAsset.Succeeded())
    {
        UStaticMeshComponent* Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
        Head->SetupAttachment(RootComponent);
        Head->SetStaticMesh(SphereAsset.Object);
        Head->SetRelativeLocation(FVector(0.0f, 0.0f, 200.0f));
        Head->SetRelativeScale3D(FVector(0.45f, 0.45f, 0.45f));
        Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AStarboundBountyTarget::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsDead || !GetWorld())
    {
        return;
    }

    APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
    if (!PlayerController || !PlayerController->GetPawn())
    {
        return;
    }

    FVector Direction = PlayerController->GetPawn()->GetActorLocation() - GetActorLocation();
    Direction.Z = 0.0f;
    const float EngagementRange = 800.0f;

    if (Direction.SizeSquared() > 1.0f && Direction.SizeSquared() <= EngagementRange * EngagementRange)
    {
        Direction.Normalize();
        SetActorRotation(Direction.Rotation());
        AddActorWorldOffset(Direction * 120.0f * DeltaTime);
    }
}

void AStarboundBountyTarget::TakeDamage(float Damage)
{
    if (bIsDead)
    {
        return;
    }

    Health -= Damage;
    if (Health <= 0.0f)
    {
        bIsDead = true;

        if (UWorld* World = GetWorld())
        {
            if (AStarboundGameMode* GameMode = World->GetAuthGameMode<AStarboundGameMode>())
            {
                GameMode->OnBountyTargetKilled();
            }
        }

        Destroy();
    }
}
