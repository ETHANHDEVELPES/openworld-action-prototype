#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "ProtoVehicle.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class OPENWORLDACTION_API AProtoVehicle : public AWheeledVehiclePawn
{
    GENERATED_BODY()

public:
    AProtoVehicle();

protected:
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    void ApplyThrottle(float Value);
    void ApplySteering(float Value);
    void ApplyHandbrake();
    void ReleaseHandbrake();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;
};
