#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"

UCLASS()
class MYFPSGAME_API AEnemySpawner : public AActor
{
    GENERATED_BODY()

public:
    AEnemySpawner();

protected:
    UPROPERTY(EditAnywhere, Category = "Spawning")
    TSubclassOf<class AEnemyCharacter> EnemyClass;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    int32 MaxEnemies = 100;

    UPROPERTY(EditAnywhere, Category = "Spawning")
    float SpawnInterval = 4.f;

    int32 SpawnedCount = 0;
    FTimerHandle SpawnTimer;

    void SpawnEnemy();

public:
    virtual void BeginPlay() override;
};