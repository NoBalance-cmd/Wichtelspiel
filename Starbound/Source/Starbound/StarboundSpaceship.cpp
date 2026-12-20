#include "StarboundSpaceship.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AStarboundSpaceship::AStarboundSpaceship()
{
    PrimaryActorTick.bCanEverTick = true;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 700.0f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->bUsePawnControlRotation = false;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (CubeAsset.Succeeded())
    {
        UStaticMeshComponent* Hull = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Hull"));
        Hull->SetupAttachment(RootComponent);
        Hull->SetStaticMesh(CubeAsset.Object);
        Hull->SetRelativeScale3D(FVector(3.0f, 1.0f, 0.4f));
        Hull->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        UStaticMeshComponent* WingLeft = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WingLeft"));
        WingLeft->SetupAttachment(RootComponent);
        WingLeft->SetStaticMesh(CubeAsset.Object);
        WingLeft->SetRelativeLocation(FVector(-30.0f, 150.0f, 0.0f));
        WingLeft->SetRelativeScale3D(FVector(1.5f, 1.5f, 0.1f));
        WingLeft->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        UStaticMeshComponent* WingRight = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WingRight"));
        WingRight->SetupAttachment(RootComponent);
        WingRight->SetStaticMesh(CubeAsset.Object);
        WingRight->SetRelativeLocation(FVector(-30.0f, -150.0f, 0.0f));
        WingRight->SetRelativeScale3D(FVector(1.5f, 1.5f, 0.1f));
        WingRight->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        UStaticMeshComponent* Cockpit = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Cockpit"));
        Cockpit->SetupAttachment(RootComponent);
        Cockpit->SetStaticMesh(CubeAsset.Object);
        Cockpit->SetRelativeLocation(FVector(80.0f, 0.0f, 40.0f));
        Cockpit->SetRelativeScale3D(FVector(0.6f, 0.5f, 0.4f));
        Cockpit->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AStarboundSpaceship::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const FRotator ControlRotation = GetControlRotation();
    SetActorRotation(FRotator(ControlRotation.Pitch, ControlRotation.Yaw, 0.0f));

    const FVector Delta = (GetActorForwardVector() * ForwardInput + GetActorRightVector() * RightInput + FVector(0.0f, 0.0f, VerticalInput)) * 1200.0f * DeltaTime;
    AddActorWorldOffset(Delta);
}

void AStarboundSpaceship::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AStarboundSpaceship::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AStarboundSpaceship::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Vertical"), this, &AStarboundSpaceship::Vertical);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AStarboundSpaceship::LookUp);
    PlayerInputComponent->BindAxis(TEXT("LookRight"), this, &AStarboundSpaceship::LookRight);
}

void AStarboundSpaceship::MoveForward(float Value)
{
    ForwardInput = Value;
}

void AStarboundSpaceship::MoveRight(float Value)
{
    RightInput = Value;
}

void AStarboundSpaceship::Vertical(float Value)
{
    VerticalInput = Value;
}

void AStarboundSpaceship::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AStarboundSpaceship::LookRight(float Value)
{
    AddControllerYawInput(Value);
}
