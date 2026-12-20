#include "StarboundCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "StarboundBlasterProjectile.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    struct FVisualPart
    {
        const TCHAR* Name;
        FVector Location;
        FVector Scale;
    };

    void ConfigureVisual(UStaticMeshComponent* Visual, USceneComponent* Parent, UStaticMesh* Mesh, const FVector& Location, const FVector& Scale)
    {
        Visual->SetupAttachment(Parent);
        Visual->SetStaticMesh(Mesh);
        Visual->SetRelativeLocation(Location);
        Visual->SetRelativeScale3D(Scale);
        Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

AStarboundCharacter::AStarboundCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 420.0f;
    GetCharacterMovement()->AirControl = 0.2f;
    GetCharacterMovement()->MaxWalkSpeed = 600.0f;
    GetCharacterMovement()->BrakingDecelerationWalking = 1400.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 450.0f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->bUsePawnControlRotation = false;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

    if (CubeAsset.Succeeded())
    {
        const FVisualPart CubeParts[] =
        {
            {TEXT("Torso"), FVector(0.0f, 0.0f, 95.0f), FVector(0.35f, 0.55f, 0.75f)},
            {TEXT("ChestPlate"), FVector(20.0f, 0.0f, 100.0f), FVector(0.08f, 0.45f, 0.45f)},
            {TEXT("Backpack"), FVector(-25.0f, 0.0f, 100.0f), FVector(0.18f, 0.4f, 0.5f)},
            {TEXT("ShoulderLeft"), FVector(0.0f, 45.0f, 125.0f), FVector(0.25f, 0.18f, 0.18f)},
            {TEXT("ShoulderRight"), FVector(0.0f, -45.0f, 125.0f), FVector(0.25f, 0.18f, 0.18f)},
            {TEXT("ArmLeft"), FVector(0.0f, 50.0f, 90.0f), FVector(0.18f, 0.15f, 0.45f)},
            {TEXT("ArmRight"), FVector(0.0f, -50.0f, 90.0f), FVector(0.18f, 0.15f, 0.45f)},
            {TEXT("LegLeft"), FVector(0.0f, 18.0f, 35.0f), FVector(0.22f, 0.18f, 0.55f)},
            {TEXT("LegRight"), FVector(0.0f, -18.0f, 35.0f), FVector(0.22f, 0.18f, 0.55f)},
            {TEXT("BootLeft"), FVector(10.0f, 18.0f, 5.0f), FVector(0.35f, 0.2f, 0.12f)},
            {TEXT("BootRight"), FVector(10.0f, -18.0f, 5.0f), FVector(0.35f, 0.2f, 0.12f)},
            {TEXT("Visor"), FVector(20.0f, 0.0f, 165.0f), FVector(0.08f, 0.3f, 0.12f)},
            {TEXT("BlasterBody"), FVector(45.0f, -45.0f, 90.0f), FVector(0.6f, 0.12f, 0.12f)},
            {TEXT("BlasterBarrel"), FVector(85.0f, -45.0f, 90.0f), FVector(0.4f, 0.06f, 0.06f)},
            {TEXT("BlasterGrip"), FVector(45.0f, -45.0f, 75.0f), FVector(0.12f, 0.1f, 0.25f)}
        };

        for (const FVisualPart& Part : CubeParts)
        {
            UStaticMeshComponent* Visual = CreateDefaultSubobject<UStaticMeshComponent>(Part.Name);
            ConfigureVisual(Visual, RootComponent, CubeAsset.Object, Part.Location, Part.Scale);
        }
    }

    if (SphereAsset.Succeeded())
    {
        UStaticMeshComponent* Helmet = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Helmet"));
        ConfigureVisual(Helmet, RootComponent, SphereAsset.Object, FVector(0.0f, 0.0f, 165.0f), FVector(0.5f, 0.5f, 0.5f));
    }
}

void AStarboundCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (GetActorLocation().IsNearlyZero())
    {
        SetActorLocation(FVector(0.0f, 0.0f, 100.0f));
    }
}

void AStarboundCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AStarboundCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AStarboundCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AStarboundCharacter::LookUp);
    PlayerInputComponent->BindAxis(TEXT("LookRight"), this, &AStarboundCharacter::LookRight);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AStarboundCharacter::FireBlaster);
}

void AStarboundCharacter::MoveForward(float Value)
{
    if (Controller != nullptr && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        AddMovementInput(Direction, Value);
    }
}

void AStarboundCharacter::MoveRight(float Value)
{
    if (Controller != nullptr && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);
        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        AddMovementInput(Direction, Value);
    }
}

void AStarboundCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AStarboundCharacter::LookRight(float Value)
{
    AddControllerYawInput(Value);
}

void AStarboundCharacter::FireBlaster()
{
    if (!GetWorld())
    {
        return;
    }

    const FRotator AimRotation = Controller ? Controller->GetControlRotation() : GetActorRotation();
    const FVector Direction = AimRotation.Vector();
    const FVector SpawnLocation = GetActorLocation() + FVector(0.0f, 0.0f, 100.0f) + Direction * 120.0f;

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.Owner = this;
    SpawnParameters.Instigator = this;
    SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AStarboundBlasterProjectile* Projectile = GetWorld()->SpawnActor<AStarboundBlasterProjectile>(AStarboundBlasterProjectile::StaticClass(), SpawnLocation, Direction.Rotation(), SpawnParameters);
    if (Projectile && Projectile->ProjectileMovement)
    {
        Projectile->ProjectileMovement->Velocity = Direction * Projectile->ProjectileMovement->InitialSpeed;
    }
}
