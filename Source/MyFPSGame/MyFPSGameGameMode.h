#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyFPSGameGameMode.generated.h"

class AMyFPSGameCharacter;

UCLASS()
class MYFPSGAME_API AMyFPSGameGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMyFPSGameGameMode();

    void OnEnemyDeath();
    void CheckWinCondition();    // 如果需要得分胜利，保留这个

    virtual void BeginPlay() override;

    // 辅助函数：随机出生点
    AActor* FindRandomPlayerStart();

    bool bGameEnded;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rules")
    int32 ScoreToWin = 100;


private:
    int32 EnemiesKilled;
    
};