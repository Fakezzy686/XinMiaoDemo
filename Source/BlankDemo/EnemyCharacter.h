#pragma once

#include "CoreMinimal.h"
#include "DamageableTarget.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class USkeletalMeshComponent;
class USoundBase;

UCLASS()
class BLANKDEMO_API AEnemyCharacter : public ACharacter, public IDamageableTarget
{
    GENERATED_BODY()

public:
    AEnemyCharacter();

    virtual void Tick(float DeltaSeconds) override;
    virtual void HandleCanHit() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Visual")
    USkeletalMeshComponent* BodyMesh;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float DetectionRadius = 1400.f;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float AttackRadius = 115.f;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    int32 Health = 2;

    UPROPERTY(EditAnywhere, Category = "Enemy")
    float AttackCooldown = 1.f;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* HitSound = nullptr;

    float AttackTimer = 0.f;

    void Defeat();
};
