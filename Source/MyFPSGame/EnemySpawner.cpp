#include "EnemySpawner.h"
#include "EnemyCharacter.h"
#include "Engine/World.h"
#include "MyFPSGameGameMode.h"

AEnemySpawner::AEnemySpawner()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AEnemySpawner::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority())
        GetWorldTimerManager().SetTimer(SpawnTimer, this, &AEnemySpawner::SpawnEnemy, SpawnInterval, true);
}

void AEnemySpawner::SpawnEnemy()
{
    if (!HasAuthority()) return;
    if (SpawnedCount >= MaxEnemies)
    {
        GetWorldTimerManager().ClearTimer(SpawnTimer);
        return;
    }
    AMyFPSGameGameMode* GM = Cast<AMyFPSGameGameMode>(GetWorld()->GetAuthGameMode());
    if (GM && GM->bGameEnded) return;
    if (EnemyClass)
    {
        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        AEnemyCharacter* NewEnemy = GetWorld()->SpawnActor<AEnemyCharacter>(EnemyClass, GetActorLocation(), GetActorRotation(), SpawnParams);
        if (NewEnemy) SpawnedCount++;
    }
}