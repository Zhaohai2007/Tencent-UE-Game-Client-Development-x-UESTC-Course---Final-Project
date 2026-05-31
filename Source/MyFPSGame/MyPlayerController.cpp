#include "MyPlayerController.h"
#include "Engine/Engine.h"

void AMyPlayerController::ClientShowDamage_Implementation(float Damage, float NewHealth)
{
    GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red,
        FString::Printf(TEXT("Someone took %.0f damage! Health: %.0f"), Damage, NewHealth));
}

void AMyPlayerController::ClientShowScore_Implementation(int32 Score)
{
    GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow,
        FString::Printf(TEXT("Someone +%d SCORE!"), Score));
}

void AMyPlayerController::ClientShowDeath_Implementation(float RespawnTime)
{
    GEngine->AddOnScreenDebugMessage(-1, RespawnTime, FColor::Red,
       FString::Printf(TEXT("Someone died! Respawning in %.1f seconds..."), RespawnTime));
}