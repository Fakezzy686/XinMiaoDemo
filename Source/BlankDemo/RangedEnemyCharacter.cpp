#include "RangedEnemyCharacter.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnemyProjectile.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
#include "XMGameMode.h"
#include "XMPlayerCharacter.h"

ARangedEnemyCharacter::ARangedEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();

    GetCapsuleComponent()->InitCapsuleSize(38.f, 88.f);

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 360.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 180.f;

    BodyMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(RootComponent);
    BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
    BodyMesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
    BodyMesh->SetRelativeScale3D(FVector(1.15f, 1.15f, 1.15f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> BeholderMesh(
        TEXT("/Game/MonsterForSurvivalGame/Mesh/PBR/Beholder_SK.Beholder_SK")
    );
    if (BeholderMesh.Succeeded())
    {
        BodyMesh->SetSkeletalMesh(BeholderMesh.Object);
    }
}

void ARangedEnemyCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn)
    {
        return;
    }

    AXMPlayerCharacter* PlayerCharacter = Cast<AXMPlayerCharacter>(PlayerPawn);
    if (PlayerCharacter && PlayerCharacter->IsDefeated())
    {
        return;
    }

    const FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size();

    if (Distance > DetectionRadius)
    {
        return;
    }

    const FVector DirectionToPlayer = ToPlayer.GetSafeNormal();
    const FRotator FacePlayerRotation(0.f, DirectionToPlayer.Rotation().Yaw, 0.f);
    SetActorRotation(FMath::RInterpTo(GetActorRotation(), FacePlayerRotation, DeltaSeconds, 6.f));

    if (Distance > PreferredRange)
    {
        AddMovementInput(DirectionToPlayer, 0.6f);
    }
    else if (Distance < PreferredRange * 0.65f)
    {
        AddMovementInput(-DirectionToPlayer, 0.6f);
    }

    ShootTimer += DeltaSeconds;
    if (Distance <= ShootRadius && ShootTimer >= ShootCooldown)
    {
        ShootTimer = 0.f;
        ShootAtPlayer(PlayerPawn);
    }
}

void ARangedEnemyCharacter::ShootAtPlayer(APawn* PlayerPawn)
{
    if (!GetWorld() || !PlayerPawn)
    {
        return;
    }

    const FVector MuzzleLocation = GetActorLocation() + GetActorForwardVector() * 45.f + FVector(0.f, 0.f, 55.f);
    const FVector AimDirection = (PlayerPawn->GetActorLocation() + FVector(0.f, 0.f, 45.f) - MuzzleLocation).GetSafeNormal();

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.Owner = this;
    SpawnParameters.Instigator = this;

    GetWorld()->SpawnActor<AEnemyProjectile>(
        AEnemyProjectile::StaticClass(),
        MuzzleLocation,
        AimDirection.Rotation(),
        SpawnParameters
    );
}

void ARangedEnemyCharacter::HandleCanHit()
{
    --Health;

    if (HitSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
    }

    if (Health <= 0)
    {
        Defeat();
    }
    else if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, TEXT("Ranged enemy damaged"));
    }
}

void ARangedEnemyCharacter::Defeat()
{
    if (AXMGameMode* GameMode = Cast<AXMGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->RegisterTargetCleared();
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("Ranged enemy defeated"));
    }

    Destroy();
}

