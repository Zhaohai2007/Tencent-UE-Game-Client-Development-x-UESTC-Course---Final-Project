#include "MyFPSGameCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "MyFPSGameProjectile.h"
#include "MyFPSGameGameMode.h"
#include "MyPlayerController.h"

AMyFPSGameCharacter::AMyFPSGameCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
    FirstPersonCameraComponent->SetRelativeLocation(FVector(-39.56f, 1.75f, 64.f));
    FirstPersonCameraComponent->bUsePawnControlRotation = true;
    GetCharacterMovement()->MaxWalkSpeed = 600.f;
    Health = MaxHealth;
    PlayerScore = 0;
    bIsDead = false;
    bReplicates = true;
    SetReplicateMovement(true);
    LastHealth = MaxHealth;
    LastScore = 0;
    bLastDead = false;
    UI_Health = MaxHealth;
    UI_Score = 0;
}

void AMyFPSGameCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority() && GetController())
    {
        SetOwner(GetController());  // 保证 Client RPC 只发给该 Controller 的客户端
    }
}

void AMyFPSGameCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 只在本地玩家控制的角色上检测
    if (!IsLocallyControlled()) return;

    // 检测血量变化（受伤）
    //if (Health != LastHealth)
    //{
    //    if (Health < LastHealth)
     //   {
    //        float Damage = LastHealth - Health;
    //        GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red,
     //           FString::Printf(TEXT("You took %.0f damage! Health: %.0f"), Damage, Health));
     //   }
     //   LastHealth = Health;
   // }

    // 检测死亡（刚刚死亡）
    //if (bIsDead && !bLastDead)
    //{
    //    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Someone died! Respawning in 3 seconds..."));
    //}
    bLastDead = bIsDead;

    if (IsLocallyControlled())
    {
        UpdateUI();
    }
}

void AMyFPSGameCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &AMyFPSGameCharacter::OnFire);
    PlayerInputComponent->BindAxis("MoveForward", this, &AMyFPSGameCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &AMyFPSGameCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
}

void AMyFPSGameCharacter::MoveForward(float Value)
{
    if (Value != 0.0f) AddMovementInput(GetActorForwardVector(), Value);
}

void AMyFPSGameCharacter::MoveRight(float Value)
{
    if (Value != 0.0f) AddMovementInput(GetActorRightVector(), Value);
}

void AMyFPSGameCharacter::OnFire()
{
    if (bIsDead) return;
    ServerFire();
}

void AMyFPSGameCharacter::ServerFire_Implementation()
{
    if (bIsDead) return;
    UWorld* World = GetWorld();
    if (!World) return;

    // 从角色正前方 + 眼睛高度发射
    FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 100.f + FVector(0, 0, 50.f);
    FRotator SpawnRotation = GetControlRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.Instigator = GetInstigator();

    AMyFPSGameProjectile* Projectile = World->SpawnActor<AMyFPSGameProjectile>(SpawnLocation, SpawnRotation, SpawnParams);
    if (Projectile) Projectile->SetOwner(this);
}

float AMyFPSGameCharacter::TakeDamage(float Damage, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (!HasAuthority() || bIsDead) return 0.f;
    Health = FMath::Clamp(Health - Damage, 0.f, MaxHealth);
    OnRep_Health();

    if (AMyPlayerController* PC = Cast<AMyPlayerController>(GetController()))
    {
        PC->ClientShowDamage(Damage, Health);
    }

    if (Health <= 0.f)
    {
        bIsDead = true;
        GetMesh()->SetVisibility(false);
        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        if (AMyPlayerController* PC = Cast<AMyPlayerController>(GetController()))
        {
            PC->ClientShowDeath(3.0f);
        }
        StartRespawnTimer();
    }
    return Damage;
}

void AMyFPSGameCharacter::OnRep_Health() {}

void AMyFPSGameCharacter::AddScore(int32 Amount)
{
    if (!HasAuthority()) return;
    PlayerScore += Amount;
    if (AMyFPSGameGameMode* GM = Cast<AMyFPSGameGameMode>(GetWorld()->GetAuthGameMode()))
    {
        GM->CheckWinCondition();
    }
    if (AMyPlayerController* PC = Cast<AMyPlayerController>(GetController()))
    {
        PC->ClientShowScore(Amount);
    }
}

//void AMyFPSGameCharacter::ClientShowDamage_Implementation(float Damage, float NewHealth)
//{
//    if (!IsLocallyControlled()) return;  // 关键：只有本地玩家控制的角色才显示
 //   GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red,
 //       FString::Printf(TEXT("You took %.0f damage! Health: %.0f"), Damage, NewHealth));
//}

//void AMyFPSGameCharacter::ClientShowScore_Implementation(int32 Score)
//{
 //   if (!IsLocallyControlled()) return;
 //   GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow,
 //       FString::Printf(TEXT("+%d SCORE!"), Score));
//}

//void AMyFPSGameCharacter::ClientShowDeath_Implementation(float RespawnTime)
//{
//    if (!IsLocallyControlled()) return;
//    GEngine->AddOnScreenDebugMessage(-1, RespawnTime, FColor::Red,
//        FString::Printf(TEXT("You died! Respawning in %.1f seconds..."), RespawnTime));
//}

void AMyFPSGameCharacter::StartRespawnTimer()
{
    GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AMyFPSGameCharacter::Respawn, 3.0f, false);
}

void AMyFPSGameCharacter::Respawn()
{
    if (!HasAuthority()) return;
    Health = MaxHealth;
    bIsDead = false;
    GetMesh()->SetVisibility(true);
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    if (AMyFPSGameGameMode* GM = Cast<AMyFPSGameGameMode>(GetWorld()->GetAuthGameMode()))
    {
        AActor* Start = GM->FindRandomPlayerStart();
        if (Start)
        {
            SetActorLocation(Start->GetActorLocation());
            SetActorRotation(Start->GetActorRotation());
        }
    }
}

void AMyFPSGameCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AMyFPSGameCharacter, Health);
    DOREPLIFETIME(AMyFPSGameCharacter, MaxHealth);
    DOREPLIFETIME(AMyFPSGameCharacter, PlayerScore);
}

void AMyFPSGameCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);
    if (HasAuthority())
    {
        SetOwner(NewController);
    }
}

void AMyFPSGameCharacter::OnRep_Score()
{
    if (!IsLocallyControlled()) return;

    int32 Delta = PlayerScore - LastScore;
    if (Delta > 0)
    {
       // GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow,
       //     FString::Printf(TEXT("+%d SCORE!"), Delta));
    }
    LastScore = PlayerScore;
}

void AMyFPSGameCharacter::UpdateUI()
{
    UI_Health = Health;
    UI_Score = PlayerScore;
}