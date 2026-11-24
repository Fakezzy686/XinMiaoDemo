// 部分代码由ai编写

#include "XMPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "CokeProjectile.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "InteractableFridge.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AXMPlayerCharacter::AXMPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = true;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
    GetCharacterMovement()->JumpZVelocity = 550.f;
    GetCharacterMovement()->AirControl = 0.45f;
    GetCharacterMovement()->MaxWalkSpeed = 450.f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 500.f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    BodyMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(RootComponent);
    BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -35.f));
    BodyMesh->SetRelativeScale3D(FVector(0.55f, 0.55f, 1.2f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> BodyMeshObj(
        TEXT("/Game/MonsterForSurvivalGame/Mesh/PBR/Mushroom_SK.Mushroom_SK")
    );

    if (BodyMeshObj.Succeeded())
    {
        BodyMesh->SetSkeletalMesh(BodyMeshObj.Object);
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> JumpSoundObj(TEXT("/Game/music/可爱.可爱"));
    if (JumpSoundObj.Succeeded())
    {
        JumpSound = JumpSoundObj.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> ThrowSoundObj(TEXT("/Game/music/嗖.嗖"));
    if (ThrowSoundObj.Succeeded())
    {
        ThrowSound = ThrowSoundObj.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> HitSoundObj(TEXT("/Game/music/怪物死亡.怪物死亡"));
    if (HitSoundObj.Succeeded())
    {
        HitSound = HitSoundObj.Object;
    }
}

void AXMPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    RespawnLocation = GetActorLocation();
    RespawnRotation = GetActorRotation();
}
void AXMPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AXMPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AXMPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AXMPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AXMPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AXMPlayerCharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AXMPlayerCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("ThrowCan"), IE_Pressed, this, &AXMPlayerCharacter::ThrowCan);
    PlayerInputComponent->BindAction(TEXT("ToggleShootMode"), IE_Pressed, this, &AXMPlayerCharacter::ToggleShootMode);
    PlayerInputComponent->BindKey(EKeys::B, IE_Pressed, this, &AXMPlayerCharacter::StartUnstuckHold);
    PlayerInputComponent->BindKey(EKeys::B, IE_Released, this, &AXMPlayerCharacter::StopUnstuckHold);
}

void AXMPlayerCharacter::Jump()
{
    if (bIsDefeated)
    {
        return;
    }

    Super::Jump();

    if (JumpSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, JumpSound, GetActorLocation());
    }
}
void AXMPlayerCharacter::NotifyNearbyFridge(AInteractableFridge* Fridge)
{
    NearbyFridge = Fridge;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Press E to absorb the fridge"));
    }
}

void AXMPlayerCharacter::ClearNearbyFridge(AInteractableFridge* Fridge)
{
    if (NearbyFridge == Fridge)
    {
        NearbyFridge = nullptr;
    }
}

void AXMPlayerCharacter::MoveForward(float Value)
{
    if (bIsDefeated)
    {
        return;
    }

    if (Controller && Value != 0.f)
    {
        const FRotator Rotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::X), Value);
    }
}

void AXMPlayerCharacter::MoveRight(float Value)
{
    if (bIsDefeated)
    {
        return;
    }

    if (Controller && Value != 0.f)
    {
        const FRotator Rotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
        AddMovementInput(FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void AXMPlayerCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void AXMPlayerCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}

void AXMPlayerCharacter::Interact()
{
    if (bIsDefeated)
    {
        return;
    }

    if (!NearbyFridge || bHasAbsorbedFridge)
    {
        return;
    }

    bHasAbsorbedFridge = true;
    AbsorbedFridge = NearbyFridge;
    AbsorbedFridge->Absorb(this);
    BodyMesh->SetHiddenInGame(true);
    NearbyFridge = nullptr;

    GetCharacterMovement()->MaxWalkSpeed = 780.f;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, TEXT("Fridge absorbed. Coke throw unlocked."));
    }
}

void AXMPlayerCharacter::ThrowCan()
{
    if (bIsDefeated)
    {
        return;
    }

    if (!bHasAbsorbedFridge)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Absorb the fridge first"));
        }

        return;
    }

    if (!GetWorld())
    {
        return;
    }

    if (AbsorbedFridge)
    {
        AbsorbedFridge->PlayShootDoorAnimation();
    }

    FVector CameraWorldLocation;
    FVector CameraWorldDirection;
    FVector AimTarget = GetActorLocation() + GetActorForwardVector() * 10000.f;

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        int32 ViewportSizeX = 0;
        int32 ViewportSizeY = 0;
        PlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);

        if (ViewportSizeX > 0 && ViewportSizeY > 0 &&
            PlayerController->DeprojectScreenPositionToWorld(
                ViewportSizeX * 0.5f,
                ViewportSizeY * 0.5f,
                CameraWorldLocation,
                CameraWorldDirection
            ))
        {
            const FVector TraceEnd = CameraWorldLocation + CameraWorldDirection * 10000.f;

            FHitResult AimHit;
            FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(CokeAimTrace), false, this);
            if (AbsorbedFridge)
            {
                QueryParams.AddIgnoredActor(AbsorbedFridge);
            }

            if (GetWorld()->LineTraceSingleByChannel(AimHit, CameraWorldLocation, TraceEnd, ECC_Visibility, QueryParams))
            {
                AimTarget = AimHit.ImpactPoint;
            }
            else
            {
                AimTarget = TraceEnd;
            }
        }
    }

    const FVector SpawnLocation =
        GetActorLocation()
        + GetActorForwardVector() * 110.f
        + FVector(0.f, 0.f, 55.f);

    const FVector AimDirection = (AimTarget - SpawnLocation).GetSafeNormal();
    const FRotator SpawnRotation = AimDirection.Rotation();

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.Owner = this;
    SpawnParameters.Instigator = this;

    GetWorld()->SpawnActor<ACokeProjectile>(
        ACokeProjectile::StaticClass(),
        SpawnLocation,
        SpawnRotation,
        SpawnParameters
    );

    if (ThrowSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, ThrowSound, SpawnLocation);
    }
}

void AXMPlayerCharacter::ToggleShootMode()
{
    if (bIsDefeated)
    {
        return;
    }

    bShootMode = !bShootMode;

    if (bShootMode)
    {
        ApplyShootCamera();

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Cyan, TEXT("Shoot Mode ON"));
        }
    }
    else
    {
        ApplyNormalCamera();

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 1.5f, FColor::Cyan, TEXT("Shoot Mode OFF"));
        }
    }
}

void AXMPlayerCharacter::ApplyNormalCamera()
{
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->TargetArmLength = 500.f;
    CameraBoom->SocketOffset = FVector::ZeroVector;
    CameraBoom->SetRelativeRotation(FRotator::ZeroRotator);

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        const FRotator CurrentRotation = PlayerController->GetControlRotation();
        PlayerController->SetControlRotation(FRotator(-10.f, CurrentRotation.Yaw, 0.f));
    }
}

void AXMPlayerCharacter::ApplyShootCamera()
{
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->TargetArmLength = 550.f;
    CameraBoom->SocketOffset = FVector(0.f, 260.f, 180.f);
    CameraBoom->SetRelativeRotation(FRotator::ZeroRotator);

    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        const FRotator CurrentRotation = PlayerController->GetControlRotation();
        PlayerController->SetControlRotation(FRotator(-42.f, CurrentRotation.Yaw, 0.f));
    }
}

void AXMPlayerCharacter::StartUnstuckHold()
{
    if (!GetWorld())
    {
        return;
    }

    GetWorldTimerManager().ClearTimer(UnstuckTimerHandle);
    GetWorldTimerManager().SetTimer(UnstuckTimerHandle, this, &AXMPlayerCharacter::TeleportToRespawnPoint, UnstuckHoldSeconds, false);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, UnstuckHoldSeconds, FColor::Yellow, TEXT("Holding B: unstuck..."));
    }
}

void AXMPlayerCharacter::StopUnstuckHold()
{
    if (GetWorld())
    {
        GetWorldTimerManager().ClearTimer(UnstuckTimerHandle);
    }
}

void AXMPlayerCharacter::TeleportToRespawnPoint()
{
    GetWorldTimerManager().ClearTimer(UnstuckTimerHandle);

    TeleportTo(RespawnLocation + FVector(0.f, 0.f, 30.f), RespawnRotation, false, true);
    GetCharacterMovement()->StopMovementImmediately();

    CurrentHealth = MaxHealth;
    bIsDefeated = false;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, TEXT("Unstuck: returned to start"));
    }
}
void AXMPlayerCharacter::TakeEnemyHit(const FVector& KnockbackDirection)
{
    if (bIsDefeated)
    {
        return;
    }

    --CurrentHealth;

    if (HitSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
    }

    const FVector HorizontalKnockback = FVector(KnockbackDirection.X, KnockbackDirection.Y, 0.f).GetSafeNormal();
    if (!HorizontalKnockback.IsNearlyZero())
    {
        LaunchCharacter(HorizontalKnockback * 520.f + FVector(0.f, 0.f, 120.f), true, true);
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red,
            FString::Printf(TEXT("Player HP: %d / %d"), CurrentHealth, MaxHealth));
    }

    if (CurrentHealth <= 0)
    {
        bIsDefeated = true;
        GetCharacterMovement()->StopMovementImmediately();

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor::Red, TEXT("Mission Failed"));
        }
    }
}

bool AXMPlayerCharacter::IsDefeated() const
{
    return bIsDefeated;
}
int32 AXMPlayerCharacter::GetCurrentHealth() const
{
    return CurrentHealth;
}

int32 AXMPlayerCharacter::GetMaxHealth() const
{
    return MaxHealth;
}


















