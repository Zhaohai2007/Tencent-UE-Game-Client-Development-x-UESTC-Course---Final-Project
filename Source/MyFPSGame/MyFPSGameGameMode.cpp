#include "MyFPSGameGameMode.h"
#include "MyFPSGameCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "Engine/World.h"
#include "MyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"

AMyFPSGameGameMode::AMyFPSGameGameMode()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerBP(TEXT("/Game/Blueprints/BP_Player_Human"));
    if (PlayerBP.Succeeded())
    {
        DefaultPawnClass = PlayerBP.Class;
    }
    else
    {
        DefaultPawnClass = AMyFPSGameCharacter::StaticClass();
    }
    static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBP(TEXT("/Game/Blueprints/BP_MyPlayerController"));
    if (PlayerControllerBP.Succeeded())
    {
        PlayerControllerClass = PlayerControllerBP.Class;
    }
    else
    {
        PlayerControllerClass = AMyPlayerController::StaticClass();
    }
    EnemiesKilled = 0;
    bGameEnded = false;
    

}

void AMyFPSGameGameMode::BeginPlay()
{
    Super::BeginPlay();
   
}

void AMyFPSGameGameMode::OnEnemyDeath()
{
    if (!HasAuthority() || bGameEnded) return;

    EnemiesKilled++;
    //GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Orange,
    //    FString::Printf(TEXT("Enemies killed: %d / 5"), EnemiesKilled));

    //if (EnemiesKilled >= 5)
    //{
     //   bGameEnded = true;
     //   GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("VICTORY! You killed 5 enemies."));
    //}
}

void AMyFPSGameGameMode::CheckWinCondition()
{
    if (!HasAuthority() || bGameEnded) return;

    // 遍历所有玩家，检查个人得分
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (PC)
        {
            AMyFPSGameCharacter* Player = Cast<AMyFPSGameCharacter>(PC->GetPawn());
            if (Player && Player->GetPlayerScore() >= ScoreToWin)
            {
                bGameEnded = true;
                FString WinMsg = FString::Printf(TEXT("%s WINS!"), *Player->GetName());
                // 使用屏幕调试消息，在所有客户端显示
                GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, WinMsg);
                return;
            }
        }
    }
}

AActor* AMyFPSGameGameMode::FindRandomPlayerStart()
{
    TArray<AActor*> PlayerStarts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);
    if (PlayerStarts.Num() > 0)
    {
        int32 Index = FMath::RandRange(0, PlayerStarts.Num() - 1);
        return PlayerStarts[Index];
    }
    return nullptr;
}