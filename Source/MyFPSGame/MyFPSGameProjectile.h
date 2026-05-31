#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyFPSGameProjectile.generated.h"

UCLASS()
class MYFPSGAME_API AMyFPSGameProjectile : public AActor
{
    GENERATED_BODY()

public:
    AMyFPSGameProjectile();

protected:
    UPROPERTY(VisibleAnywhere)
    class USphereComponent* CollisionComponent;

    UPROPERTY(VisibleAnywhere)
    class UProjectileMovementComponent* ProjectileMovementComponent;

    UPROPERTY(Replicated, EditAnywhere, Category = "Combat")
    float Damage = 25.f;

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

public:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};