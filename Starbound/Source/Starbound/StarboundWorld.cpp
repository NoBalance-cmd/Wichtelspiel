#include "StarboundWorld.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    void ConfigureBox(UStaticMeshComponent* Box, UStaticMesh* CubeMesh, const FVector& Location, const FVector& Scale)
    {
        Box->SetStaticMesh(CubeMesh);
        Box->SetRelativeLocation(Location);
        Box->SetRelativeScale3D(Scale);
        Box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Box->SetCollisionObjectType(ECC_WorldStatic);
    }
}

AStarboundWorld::AStarboundWorld()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (CubeAsset.Succeeded())
    {
        UStaticMesh* CubeMesh = CubeAsset.Object;

        UStaticMeshComponent* Floor = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor"));
        Floor->SetupAttachment(RootComponent);
        ConfigureBox(Floor, CubeMesh, FVector(0.0f, 0.0f, -25.0f), FVector(50.0f, 50.0f, 0.5f));

        UStaticMeshComponent* CrateA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CrateA"));
        CrateA->SetupAttachment(RootComponent);
        ConfigureBox(CrateA, CubeMesh, FVector(500.0f, 0.0f, 50.0f), FVector(1.0f, 1.0f, 1.0f));

        UStaticMeshComponent* CrateB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CrateB"));
        CrateB->SetupAttachment(RootComponent);
        ConfigureBox(CrateB, CubeMesh, FVector(-450.0f, 300.0f, 50.0f), FVector(1.0f, 1.0f, 1.0f));

        UStaticMeshComponent* NorthWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("NorthWall"));
        NorthWall->SetupAttachment(RootComponent);
        ConfigureBox(NorthWall, CubeMesh, FVector(0.0f, 2400.0f, 250.0f), FVector(50.0f, 1.0f, 5.0f));

        UStaticMeshComponent* SouthWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SouthWall"));
        SouthWall->SetupAttachment(RootComponent);
        ConfigureBox(SouthWall, CubeMesh, FVector(0.0f, -2400.0f, 250.0f), FVector(50.0f, 1.0f, 5.0f));

        UStaticMeshComponent* EastWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EastWall"));
        EastWall->SetupAttachment(RootComponent);
        ConfigureBox(EastWall, CubeMesh, FVector(2400.0f, 0.0f, 250.0f), FVector(1.0f, 50.0f, 5.0f));

        UStaticMeshComponent* WestWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WestWall"));
        WestWall->SetupAttachment(RootComponent);
        ConfigureBox(WestWall, CubeMesh, FVector(-2400.0f, 0.0f, 250.0f), FVector(1.0f, 50.0f, 5.0f));
    }

    UDirectionalLightComponent* Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    Sun->SetupAttachment(RootComponent);
    Sun->SetRelativeRotation(FRotator(-50.0f, -30.0f, 0.0f));
    Sun->SetIntensity(3.0f);
}
