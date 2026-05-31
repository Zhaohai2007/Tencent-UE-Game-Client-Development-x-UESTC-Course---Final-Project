#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyFPSGameCharacter.generated.h"

UCLASS()
class MYFPSGAME_API AMyFPSGameCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMyFPSGameCharacter();

    void OnFire();
    void AddScore(int32 Amount);
    void Respawn();

    bool IsDead() const { return bIsDead; }
    float GetHealthPercent() const { return Health / MaxHealth; }
    int32 GetPlayerScore() const { return PlayerScore; }

    // 客户端 RPC 声明（只声明一次）
    //UFUNCTION(Client, Reliable)
    //void ClientShowDamage(float Damage, float NewHealth);

    //UFUNCTION(Client, Reliable)
    //void ClientShowScore(int32 Score);

    //UFUNCTION(Client, Reliable)
    //void ClientShowDeath(float RespawnTime);

    virtual void PossessedBy(AController* NewController) override;

    UFUNCTION()
    void OnRep_Score();

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    float UI_Health;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    int32 UI_Score;

    void UpdateUI();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
    virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UCameraComponent* FirstPersonCameraComponent;

    UPROPERTY(ReplicatedUsing = OnRep_Health)
    float Health;

    UPROPERTY(Replicated)
    float MaxHealth = 100.f;

    UPROPERTY(ReplicatedUsing = OnRep_Score)
    int32 PlayerScore = 0;

    bool bIsDead = false;

    UFUNCTION()
    void OnRep_Health();

    UFUNCTION(Server, Reliable)
    void ServerFire();

    void MoveForward(float Value);
    void MoveRight(float Value);

private:
    FTimerHandle RespawnTimerHandle;
    void StartRespawnTimer();
    float LastHealth;
    int32 LastScore;
    bool bLastDead;
};