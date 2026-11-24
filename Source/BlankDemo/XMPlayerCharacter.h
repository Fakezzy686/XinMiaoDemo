#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "XMPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USkeletalMeshComponent;
class USoundBase;
class AInteractableFridge;

UCLASS()
class BLANKDEMO_API AXMPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AXMPlayerCharacter();

    virtual void BeginPlay() override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    virtual void Jump() override;

    void NotifyNearbyFridge(AInteractableFridge* Fridge);
    void ClearNearbyFridge(AInteractableFridge* Fridge);
    void TakeEnemyHit(const FVector& KnockbackDirection = FVector::ZeroVector);
    bool IsDefeated() const;
    int32 GetCurrentHealth() const;
    int32 GetMaxHealth() const;

private:
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    USpringArmComponent* CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    UCameraComponent* FollowCamera;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    USkeletalMeshComponent* BodyMesh;

    UPROPERTY()
    AInteractableFridge* NearbyFridge = nullptr;

    UPROPERTY()
    AInteractableFridge* AbsorbedFridge = nullptr;

    UPROPERTY(EditAnywhere, Category = "Player")
    int32 MaxHealth = 3;

    int32 CurrentHealth = 3;

    bool bIsDefeated = false;
    bool bHasAbsorbedFridge = false;
    bool bShootMode = false;

    FVector RespawnLocation = FVector::ZeroVector;
    FRotator RespawnRotation = FRotator::ZeroRotator;
    FTimerHandle UnstuckTimerHandle;

    UPROPERTY(EditAnywhere, Category = "Player|Unstuck")
    float UnstuckHoldSeconds = 1.2f;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* JumpSound = nullptr;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* ThrowSound = nullptr;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* HitSound = nullptr;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Interact();
    void ThrowCan();
    void ToggleShootMode();
    void ApplyNormalCamera();
    void ApplyShootCamera();
    void StartUnstuckHold();
    void StopUnstuckHold();
    void TeleportToRespawnPoint();
};






