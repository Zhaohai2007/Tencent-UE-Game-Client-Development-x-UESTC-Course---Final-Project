#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class MYFPSGAME_API AEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AEnemyCharacter();

    void TakeDamageFromBullet(float Damage);  // ÐÂÔö


protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(Replicated)
    float Health;

    UPROPERTY(EditAnywhere, Category = "Combat")
    float AttackDamage = 10.f;

    UPROPERTY(EditAnywhere, Category = "Combat")
    float AttackRange = 250.f;

    UPROPERTY(EditAnywhere, Category = "Combat")
    float AttackCooldown = 1.f;

    UPROPERTY(EditAnywhere, Category = "Combat")
    float ChaseRange = 2000.f;

    AActor* CurrentTarget;
    float LastAttackTime;
    bool bIsDead;

    void ChasePlayer();
    void TryAttack();
    void Die();

public:
    bool IsDead() const { return bIsDead; }
};