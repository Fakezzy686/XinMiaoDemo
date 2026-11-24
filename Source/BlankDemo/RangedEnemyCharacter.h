#pragma once

#include "CoreMinimal.h"
#include "DamageableTarget.h"
#include "GameFramework/Character.h"
#include "RangedEnemyCharacter.generated.h"

class USkeletalMeshComponent;
class USoundBase;

UCLASS()
class BLANKDEMO_API ARangedEnemyCharacter : public ACharacter, public IDamageableTarget
{
    GENERATED_BODY()

public:
    ARangedEnemyCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual void HandleCanHit() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Visual")
    USkeletalMeshComponent* BodyMesh;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float DetectionRadius = 1800.f;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float PreferredRange = 520.f;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float ShootRadius = 1500.f;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    int32 Health = 2;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float ShootCooldown = 1.4f;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* HitSound = nullptr;

    float ShootTimer = 0.f;

    void ShootAtPlayer(APawn* PlayerPawn);
    void Defeat();
};
