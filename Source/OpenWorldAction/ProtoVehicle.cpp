#include "ProtoVehicle.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

AProtoVehicle::AProtoVehicle()
{
    PrimaryActorTick.bCanEverTick = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 550.f;
    CameraBoom->bUsePawnControlRotation = false;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 8.f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
}

void AProtoVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("VehicleThrottle", this, &AProtoVehicle::ApplyThrottle);
    PlayerInputComponent->BindAxis("VehicleSteering", this, &AProtoVehicle::ApplySteering);
    PlayerInputComponent->BindAction("VehicleHandbrake", IE_Pressed, this, &AProtoVehicle::ApplyHandbrake);
    PlayerInputComponent->BindAction("VehicleHandbrake", IE_Released, this, &AProtoVehicle::ReleaseHandbrake);
}

void AProtoVehicle::ApplyThrottle(float Value)
{
    GetVehicleMovementComponent()->SetThrottleInput(Value);
}

void AProtoVehicle::ApplySteering(float Value)
{
    GetVehicleMovementComponent()->SetSteeringInput(Value);
}

void AProtoVehicle::ApplyHandbrake()
{
    GetVehicleMovementComponent()->SetHandbrakeInput(true);
}

void AProtoVehicle::ReleaseHandbrake()
{
    GetVehicleMovementComponent()->SetHandbrakeInput(false);
}
