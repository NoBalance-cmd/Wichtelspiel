#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "StarboundSpaceship.generated.h"

UCLASS()
class STARBOUND_API AStarboundSpaceship : public APawn
{
    GENERATED_BODY()

public:
    AStarboundSpaceship();

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Vertical(float Value);
    void LookUp(float Value);
    void LookRight(float Value);

    float ForwardInput = 0.0f;
    float RightInput = 0.0f;
    float VerticalInput = 0.0f;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class USpringArmComponent* CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    class UCameraComponent* FollowCamera;
};
