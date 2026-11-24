// 部分代码由ai编写

#include "EnemyCharacter.h"

#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
#include "XMGameMode.h"
#include "XMPlayerCharacter.h"

AEnemyCharacter::AEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();

    GetCapsuleComponent()->InitCapsuleSize(38.f, 88.f);

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 420.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 250.f;

    BodyMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(RootComponent);
    BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
    BodyMesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
    BodyMesh->SetRelativeScale3D(FVector(1.f, 1.f, 1.f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> TurtleShellMesh(
        TEXT("/Game/MonsterForSurvivalGame/Mesh/PBR/TurtleShell_SK.TurtleShell_SK")
    );
    if (TurtleShellMesh.Succeeded())
    {
        BodyMesh->SetSkeletalMesh(TurtleShellMesh.Object);
    }
}

void AEnemyCharacter::Tick(float DeltaSeconds)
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

    if (Distance < DetectionRadius && Distance > AttackRadius)
    {
        AddMovementInput(ToPlayer.GetSafeNormal(), 1.f);
    }
    else if (Distance <= AttackRadius && PlayerCharacter)
    {
        AttackTimer += DeltaSeconds;

        if (AttackTimer >= AttackCooldown)
        {
            AttackTimer = 0.f;
            PlayerCharacter->TakeEnemyHit(ToPlayer.GetSafeNormal());

            if (GEngine)
            {
                GEngine->AddOnScreenDebugMessage(4001, 0.5f, FColor::Red, TEXT("Melee enemy hit player!"));
            }
        }
    }
    else
    {
        AttackTimer = AttackCooldown;
    }
}

void AEnemyCharacter::HandleCanHit()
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
        GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, TEXT("Melee enemy damaged"));
    }
}

void AEnemyCharacter::Defeat()
{
    if (AXMGameMode* GameMode = Cast<AXMGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->RegisterTargetCleared();
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("Melee enemy defeated"));
    }

    Destroy();
}

