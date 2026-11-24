#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CokeProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class BLANKDEMO_API ACokeProjectile : public AActor
{
    GENERATED_BODY()

public:
    ACokeProjectile();

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    USphereComponent* Collision;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* Mesh;

    UPROPERTY(VisibleAnywhere, Category = "Movement")
    UProjectileMovementComponent* ProjectileMovement;

    UFUNCTION()
    void OnHit(
        UPrimitiveComponent* HitComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        FVector NormalImpulse,
        const FHitResult& Hit
    );
};