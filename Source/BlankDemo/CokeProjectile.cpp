// 部分代码由ai编写

#include "CokeProjectile.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/Character.h"
#include "UObject/ConstructorHelpers.h"
#include "DamageableTarget.h"

ACokeProjectile::ACokeProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    InitialLifeSpan = 5.f;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    RootComponent = Collision;
    Collision->InitSphereRadius(34.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->OnComponentHit.AddDynamic(this, &ACokeProjectile::OnHit);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);//??????????????

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Script/Engine.StaticMesh'/Game/Fab/Low_Poly_Soda_Cans/low_poly_beer_cans/StaticMeshes/can-open-crushed_can-01_0.can-open-crushed_can-01_0'"));
    if (SphereMesh.Succeeded())
    {
        Mesh->SetStaticMesh(SphereMesh.Object);
    }

    Mesh->SetWorldScale3D(FVector(2.2f, 2.2f, 2.2f));

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 1800.f;
    ProjectileMovement->MaxSpeed = 1800.f;
    ProjectileMovement->ProjectileGravityScale = 0.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
}

void ACokeProjectile::OnHit(
    UPrimitiveComponent* HitComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    FVector NormalImpulse,
    const FHitResult& Hit
)
{
    if (OtherActor && OtherActor != GetOwner())
    {
        const FVector KnockbackDirection = GetActorForwardVector().GetSafeNormal();
        if (ACharacter* TargetCharacter = Cast<ACharacter>(OtherActor))
        {
            TargetCharacter->LaunchCharacter(KnockbackDirection * 420.f + FVector(0.f, 0.f, 90.f), true, true);
        }
        if (IDamageableTarget* Target = Cast<IDamageableTarget>(OtherActor))
        {
            Target->HandleCanHit();
        }
    }

    Destroy();
}





