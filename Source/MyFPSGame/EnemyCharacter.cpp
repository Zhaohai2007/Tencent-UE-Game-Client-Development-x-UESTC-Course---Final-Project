#include "EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MyFPSGameCharacter.h"
#include "MyFPSGameGameMode.h"
#include "Net/UnrealNetwork.h"
#include "AIController.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"

AEnemyCharacter::AEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    bReplicates = true;
    Health = 50.f;
    GetCharacterMovement()->MaxWalkSpeed = 400.f;

    //static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
    //if (CubeMesh.Succeeded())
    //{
    //    UStaticMeshComponent* VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
     //   VisualMesh->SetStaticMesh(CubeMesh.Object);
     //   VisualMesh->SetRelativeLocation(FVector(0, 0, -50));
     //   VisualMesh->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.6f));
     //   VisualMesh->SetupAttachment(RootComponent);
     //   VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
   // }
}

void AEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bIsDead || !HasAuthority()) return;

    // 寻找最近的存活玩家
    AActor* ClosestPlayer = nullptr;
    float ClosestDist = ChaseRange;

    for (auto It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (PC && PC->GetPawn())
        {
            AMyFPSGameCharacter* Player = Cast<AMyFPSGameCharacter>(PC->GetPawn());
            if (Player && !Player->IsDead())
            {
                float Dist = FVector::Dist(GetActorLocation(), Player->GetActorLocation());
                if (Dist < ClosestDist)
                {
                    ClosestDist = Dist;
                    ClosestPlayer = Player;
                }
            }
        }
    }

    CurrentTarget = ClosestPlayer;

    if (!CurrentTarget) return;

    float DistSq = FVector::DistSquared(GetActorLocation(), CurrentTarget->GetActorLocation());
    float AttackRangeSq = AttackRange * AttackRange;

    if (DistSq <= AttackRangeSq)
        TryAttack();
    else
        ChasePlayer();
}

void AEnemyCharacter::ChasePlayer()
{
    if (AAIController* AIC = Cast<AAIController>(GetController()))
        AIC->MoveToActor(CurrentTarget, AttackRange * 0.6f);
}

void AEnemyCharacter::TryAttack()
{
    float Now = GetWorld()->GetTimeSeconds();
    if (Now - LastAttackTime < AttackCooldown) return;
    LastAttackTime = Now;
    if (AMyFPSGameCharacter* Player = Cast<AMyFPSGameCharacter>(CurrentTarget))
        if (!Player->IsDead())
            UGameplayStatics::ApplyDamage(Player, AttackDamage, GetController(), this, nullptr);
}

float AEnemyCharacter::TakeDamage(float Damage, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (!HasAuthority() || bIsDead) return 0.f;
    Health = FMath::Clamp(Health - Damage, 0.f, 50.f);
    if (Health <= 0.f) Die();
    return Damage;
}

void AEnemyCharacter::TakeDamageFromBullet(float Damage)
{
    if (!HasAuthority() || bIsDead) return;   // 已死亡则忽略

    Health = FMath::Clamp(Health - Damage, 0.f, 50.f);

    if (Health <= 0.f)
    {
        Die();   // Die 中会设置 bIsDead 和禁用碰撞
        // 加分（只有一次）
        if (AMyFPSGameCharacter* Killer = Cast<AMyFPSGameCharacter>(GetInstigator()))
        {
            Killer->AddScore(10);
        }
    }
}

void AEnemyCharacter::Die()
{
    bIsDead = true;   // 标记死亡

    // 禁用碰撞，防止子弹继续击中
    SetActorEnableCollision(false);

    GetMesh()->SetVisibility(false);
    if (AAIController* AIC = Cast<AAIController>(GetController()))
        AIC->StopMovement();
    SetLifeSpan(1.0f);
}

void AEnemyCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AEnemyCharacter, Health);
}

