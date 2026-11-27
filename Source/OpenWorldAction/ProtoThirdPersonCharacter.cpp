#include "ProtoThirdPersonCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AProtoThirdPersonCharacter::AProtoThirdPersonCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
    GetCharacterMovement()->JumpZVelocity = 500.f;
    GetCharacterMovement()->AirControl = 0.35f;
    GetCharacterMovement()->MaxWalkSpeed = 600.f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 420.f;
    CameraBoom->bUsePawnControlRotation = true;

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
