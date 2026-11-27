#include "ProtoThirdPersonCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

AProtoThirdPersonCharacter::AProtoThirdPersonCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    UCharacterMovementComponent* Movement = GetCharacterMovement();
    Movement->bOrientRotationToMovement = true;
    Movement->RotationRate = FRotator(0.f, 420.f, 0.f);
    Movement->JumpZVelocity = 500.f;
    Movement->AirControl = 0.30f;
    Movement->MaxWalkSpeed = WalkSpeed;
    Movement->MaxAcceleration = 1800.f;
    Movement->BrakingDecelerationWalking = 1500.f;
    Movement->GroundFriction = 7.f;
    Movement->BrakingFrictionFactor = 1.8f;
    Movement->bUseSeparateBrakingFriction = true;
    Movement->BrakingFriction = 8.f;
    Movement->bCanCrouch = true;
    Movement->MaxWalkSpeedCrouched = CrouchedSpeed;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.f;
    CameraBoom->bEnableCameraRotationLag = true;
    CameraBoom->CameraRotationLagSpeed = 14.f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AProtoThirdPersonCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &AProtoThirdPersonCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AProtoThirdPersonCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &AProtoThirdPersonCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp", this, &AProtoThirdPersonCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AProtoThirdPersonCharacter::StartSprint);
    PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AProtoThirdPersonCharacter::StopSprint);
    PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &AProtoThirdPersonCharacter::ToggleCrouch);
}

void AProtoThirdPersonCharacter::MoveForward(float Value)
{
    if (Value != 0.f)
    {
        const FRotator Rotation = Controller ? Controller->GetControlRotation() : GetActorRotation();
        const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AProtoThirdPersonCharacter::MoveRight(float Value)
{
    if (Value != 0.f)
    {
        const FRotator Rotation = Controller ? Controller->GetControlRotation() : GetActorRotation();
        const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AProtoThirdPersonCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AProtoThirdPersonCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AProtoThirdPersonCharacter::StartSprint()
{
    if (!GetCharacterMovement()->IsCrouching())
    {
        GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
    }
}

void AProtoThirdPersonCharacter::StopSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = GetCharacterMovement()->IsCrouching()
        ? CrouchedSpeed
        : WalkSpeed;
}

void AProtoThirdPersonCharacter::ToggleCrouch()
{
    if (GetCharacterMovement()->IsCrouching())
    {
        UnCrouch();
        GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    }
    else
    {
        Crouch();
        GetCharacterMovement()->MaxWalkSpeed = CrouchedSpeed;
    }
}
