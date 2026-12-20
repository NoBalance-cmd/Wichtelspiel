#include "StarboundCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/SpringArmComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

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
        UStaticMeshComponent* BodyVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyVisual"));
        BodyVisual->SetupAttachment(RootComponent);
        BodyVisual->SetStaticMesh(CubeAsset.Object);
        BodyVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 80.0f));
        BodyVisual->SetRelativeScale3D(FVector(0.45f, 0.35f, 0.8f));
        BodyVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }

    if (SphereAsset.Succeeded())
    {
        UStaticMeshComponent* HeadVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadVisual"));
        HeadVisual->SetupAttachment(RootComponent);
        HeadVisual->SetStaticMesh(SphereAsset.Object);
        HeadVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 155.0f));
        HeadVisual->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
        HeadVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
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
