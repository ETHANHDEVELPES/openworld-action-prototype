#include "ProtoGameMode.h"
#include "ProtoThirdPersonCharacter.h"

AProtoGameMode::AProtoGameMode()
{
    DefaultPawnClass = AProtoThirdPersonCharacter::StaticClass();
}
