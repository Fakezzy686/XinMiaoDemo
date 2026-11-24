#include "EnemyProjectile.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "XMPlayerCharacter.h"

AEnemyProjectile::AEnemyProjectile()
{
    PrimaryActorTick.bCanEverTick = false;
    InitialLifeSpan = 6.f;

    Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    RootComponent = Collision;
    Collision->InitSphereRadius(24.f);
    Collision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    Collision->OnComponentHit.AddDynamic(this, &AEnemyProjectile::OnHit);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        Mesh->SetStaticMesh(SphereMesh.Object);
    }

    Mesh->SetWorldScale3D(FVector(0.55f, 0.55f, 0.55f));

    UMaterialInstanceDynamic* Material = Mesh->CreateAndSetMaterialInstanceDynamic(0);
    if (Material)
    {
        Material->SetVectorParameterValue(TEXT("Color"), FLinearColor::Red);
    }

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->InitialSpeed = 1650.f;
    ProjectileMovement->MaxSpeed = 1650.f;
    ProjectileMovement->ProjectileGravityScale = 0.f;
    ProjectileMovement->UpdatedComponent = Collision;
    ProjectileMovement->bInitialVelocityInLocalSpace = true;
    ProjectileMovement->Velocity = FVector::ForwardVector * ProjectileMovement->InitialSpeed;
    ProjectileMovement->bRotationFollowsVelocity = true;
}

void AEnemyProjectile::BeginPlay()
{
    Super::BeginPlay();

    if (AActor* OwnerActor = GetOwner())
    {
        Collision->IgnoreActorWhenMoving(OwnerActor, true);
    }

    ProjectileMovement->Velocity = GetActorForwardVector() * ProjectileMovement->InitialSpeed;
}
void AEnemyProjectile::OnHit(
    UPrimitiveComponent*,
    AActor* OtherActor,
    UPrimitiveComponent*,
    FVector,
    const FHitResult&
)
{
    if (OtherActor && OtherActor != GetOwner())
    {
        if (AXMPlayerCharacter* PlayerCharacter = Cast<AXMPlayerCharacter>(OtherActor))
        {
            PlayerCharacter->TakeEnemyHit(GetActorForwardVector());
        }

        Destroy();
    }
}



