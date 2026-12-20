#include "StarboundWorld.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    struct FBoxPart
    {
        const TCHAR* Name;
        FVector Location;
        FVector Scale;
    };

    void ConfigureBox(UStaticMeshComponent* Box, UStaticMesh* CubeMesh, const FVector& Location, const FVector& Scale)
    {
        Box->SetStaticMesh(CubeMesh);
        Box->SetRelativeLocation(Location);
        Box->SetRelativeScale3D(Scale);
        Box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        Box->SetCollisionObjectType(ECC_WorldStatic);
    }

    void ConfigurePointLight(UPointLightComponent* Light, USceneComponent* Parent, const FVector& Location, const FLinearColor& Color, float Intensity)
    {
        Light->SetupAttachment(Parent);
        Light->SetRelativeLocation(Location);
        Light->SetLightColor(Color);
        Light->SetIntensity(Intensity);
        Light->SetAttenuationRadius(1200.0f);
    }
}

AStarboundWorld::AStarboundWorld()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (CubeAsset.Succeeded())
    {
        const FBoxPart BoxParts[] =
        {
            {TEXT("Floor"), FVector(0.0f, 0.0f, -25.0f), FVector(50.0f, 50.0f, 0.5f)},
            {TEXT("LandingPad"), FVector(0.0f, 0.0f, 4.0f), FVector(8.0f, 8.0f, 0.08f)},
            {TEXT("PadTrimNorth"), FVector(0.0f, 800.0f, 10.0f), FVector(8.0f, 0.2f, 0.1f)},
            {TEXT("PadTrimSouth"), FVector(0.0f, -800.0f, 10.0f), FVector(8.0f, 0.2f, 0.1f)},
            {TEXT("PadTrimEast"), FVector(800.0f, 0.0f, 10.0f), FVector(0.2f, 8.0f, 0.1f)},
            {TEXT("PadTrimWest"), FVector(-800.0f, 0.0f, 10.0f), FVector(0.2f, 8.0f, 0.1f)},
            {TEXT("CrateA"), FVector(500.0f, 0.0f, 50.0f), FVector(1.0f, 1.0f, 1.0f)},
            {TEXT("CrateB"), FVector(-450.0f, 300.0f, 50.0f), FVector(1.0f, 1.0f, 1.0f)},
            {TEXT("CrateC"), FVector(500.0f, 0.0f, 140.0f), FVector(0.8f, 0.8f, 0.8f)},
            {TEXT("Tower"), FVector(-900.0f, 900.0f, 400.0f), FVector(3.0f, 3.0f, 8.0f)},
            {TEXT("Antenna"), FVector(-900.0f, 900.0f, 900.0f), FVector(0.3f, 0.3f, 2.0f)},
            {TEXT("Habitat"), FVector(900.0f, -900.0f, 250.0f), FVector(4.0f, 4.0f, 5.0f)},
            {TEXT("HabitatRoof"), FVector(900.0f, -900.0f, 520.0f), FVector(4.5f, 4.5f, 0.3f)},
            {TEXT("PipeA"), FVector(0.0f, 1200.0f, 100.0f), FVector(20.0f, 0.5f, 0.5f)},
            {TEXT("PipeB"), FVector(0.0f, 1200.0f, 250.0f), FVector(20.0f, 0.5f, 0.5f)},
            {TEXT("NorthWall"), FVector(0.0f, 2400.0f, 250.0f), FVector(50.0f, 1.0f, 5.0f)},
            {TEXT("SouthWall"), FVector(0.0f, -2400.0f, 250.0f), FVector(50.0f, 1.0f, 5.0f)},
            {TEXT("EastWall"), FVector(2400.0f, 0.0f, 250.0f), FVector(1.0f, 50.0f, 5.0f)},
            {TEXT("WestWall"), FVector(-2400.0f, 0.0f, 250.0f), FVector(1.0f, 50.0f, 5.0f)}
        };

        for (const FBoxPart& Part : BoxParts)
        {
            UStaticMeshComponent* Box = CreateDefaultSubobject<UStaticMeshComponent>(Part.Name);
            Box->SetupAttachment(RootComponent);
            ConfigureBox(Box, CubeAsset.Object, Part.Location, Part.Scale);
        }
    }

    UTextRenderComponent* TitleSign = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TitleSign"));
    TitleSign->SetupAttachment(RootComponent);
    TitleSign->SetRelativeLocation(FVector(0.0f, 1400.0f, 550.0f));
    TitleSign->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
    TitleSign->SetText(FText::FromString(TEXT("STARBOUND OUTLAW")));
    TitleSign->SetWorldSize(90.0f);
    TitleSign->SetTextRenderColor(FLinearColor(0.15f, 0.75f, 1.0f));

    UTextRenderComponent* OutpostSign = CreateDefaultSubobject<UTextRenderComponent>(TEXT("OutpostSign"));
    OutpostSign->SetupAttachment(RootComponent);
    OutpostSign->SetRelativeLocation(FVector(0.0f, -1400.0f, 350.0f));
    OutpostSign->SetText(FText::FromString(TEXT("VARETH PRIME // OUTPOST 01")));
    OutpostSign->SetWorldSize(55.0f);
    OutpostSign->SetTextRenderColor(FLinearColor(1.0f, 0.45f, 0.15f));

    UPointLightComponent* CyanLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("CyanLight"));
    ConfigurePointLight(CyanLight, RootComponent, FVector(0.0f, 1200.0f, 400.0f), FLinearColor(0.1f, 0.7f, 1.0f), 8000.0f);

    UPointLightComponent* OrangeLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("OrangeLight"));
    ConfigurePointLight(OrangeLight, RootComponent, FVector(500.0f, 0.0f, 250.0f), FLinearColor(1.0f, 0.35f, 0.1f), 5000.0f);

    UPointLightComponent* MagentaLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("MagentaLight"));
    ConfigurePointLight(MagentaLight, RootComponent, FVector(-900.0f, 900.0f, 700.0f), FLinearColor(0.8f, 0.15f, 1.0f), 6000.0f);

    UDirectionalLightComponent* Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    Sun->SetupAttachment(RootComponent);
    Sun->SetRelativeRotation(FRotator(-50.0f, -30.0f, 0.0f));
    Sun->SetLightColor(FLinearColor(1.0f, 0.75f, 0.5f));
    Sun->SetIntensity(4.0f);
}
