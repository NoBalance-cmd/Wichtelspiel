#include "StarboundNPC.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "StarboundGameMode.h"
#include "UObject/ConstructorHelpers.h"

AStarboundNPC::AStarboundNPC()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeAsset.Succeeded())
    {
        UStaticMeshComponent* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
        Body->SetupAttachment(RootComponent);
        Body->SetStaticMesh(CubeAsset.Object);
        Body->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
        Body->SetRelativeScale3D(FVector(0.4f, 0.5f, 0.8f));
        Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        UStaticMeshComponent* Vest = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Vest"));
        Vest->SetupAttachment(RootComponent);
        Vest->SetStaticMesh(CubeAsset.Object);
        Vest->SetRelativeLocation(FVector(20.0f, 0.0f, 110.0f));
        Vest->SetRelativeScale3D(FVector(0.08f, 0.4f, 0.4f));
        Vest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    if (SphereAsset.Succeeded())
    {
        UStaticMeshComponent* Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
        Head->SetupAttachment(RootComponent);
        Head->SetStaticMesh(SphereAsset.Object);
        Head->SetRelativeLocation(FVector(0.0f, 0.0f, 180.0f));
        Head->SetRelativeScale3D(FVector(0.45f, 0.45f, 0.45f));
        Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AStarboundNPC::InteractWithPlayer()
{
    if (UWorld* World = GetWorld())
    {
        if (AStarboundGameMode* GameMode = World->GetAuthGameMode<AStarboundGameMode>())
        {
            GameMode->HandleNPCInteraction();
        }
    }
}
