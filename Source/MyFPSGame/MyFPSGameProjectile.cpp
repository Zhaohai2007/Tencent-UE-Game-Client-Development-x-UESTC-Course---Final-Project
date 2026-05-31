#include "MyFPSGameProjectile.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "MyFPSGameCharacter.h"
#include "EnemyCharacter.h"
#include "Net/UnrealNetwork.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AMyFPSGameProjectile::AMyFPSGameProjectile()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    CollisionComponent->InitSphereRadius(12.0f);
    CollisionComponent->SetCollisionProfileName("BlockAllDynamic");
    RootComponent = CollisionComponent;

    ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovementComponent->SetUpdatedComponent(CollisionComponent);
    ProjectileMovementComponent->InitialSpeed = 3000.f;
    ProjectileMovementComponent->MaxSpeed = 3000.f;
    ProjectileMovementComponent->bRotationFollowsVelocity = true;

    bReplicates = true;
    CollisionComponent->OnComponentHit.AddDynamic(this, &AMyFPSGameProjectile::OnHit);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere"));
    if (SphereMesh.Succeeded())
    {
        UStaticMeshComponent* VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
        VisualMesh->SetStaticMesh(SphereMesh.Object);
        VisualMesh->SetRelativeScale3D(FVector(0.3f));
        VisualMesh->SetupAttachment(RootComponent);
        VisualMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
}

void AMyFPSGameProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (!HasAuthority()) return;

    if (OtherActor && OtherActor != this && OtherActor != GetOwner())
    {
        // 击中敌人
        if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(OtherActor))
        {
            // 如果敌人不能受伤，直接返回
            if (!Enemy->CanBeDamaged()) return;

            Enemy->TakeDamageFromBullet(Damage);
            if (Enemy->IsDead())
            {
                if (AMyFPSGameCharacter* Killer = Cast<AMyFPSGameCharacter>(GetOwner()))
                {
                    Killer->AddScore(10);   // 实际加分已在 TakeDamageFromBullet 中完成，这里可省略
                }
            }
            Destroy();
            return;
        }

        // 击中玩家
        if (AMyFPSGameCharacter* Player = Cast<AMyFPSGameCharacter>(OtherActor))
        {
            AController* InstigatorController = GetOwner() ? Cast<AController>(GetOwner()->GetInstigatorController()) : nullptr;
            UGameplayStatics::ApplyDamage(Player, Damage, InstigatorController, this, nullptr);
        }
    }

    Destroy();
}

void AMyFPSGameProjectile::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMyFPSGameProjectile, Damage);
}