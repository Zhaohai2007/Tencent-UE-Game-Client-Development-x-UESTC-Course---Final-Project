#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

UCLASS()
class MYFPSGAME_API AMyPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    UFUNCTION(Client, Reliable)
    void ClientShowDamage(float Damage, float NewHealth);

    UFUNCTION(Client, Reliable)
    void ClientShowScore(int32 Score);

    UFUNCTION(Client, Reliable)
    void ClientShowDeath(float RespawnTime);
};