#include "MushroomObstacle.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AMushroomObstacle::AMushroomObstacle()
{
    PrimaryActorTick.bCanEverTick = false;

    ObstacleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObstacleMesh"));
    RootComponent = ObstacleMesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("/Script/Engine.StaticMesh'/Game/Fantasy_Free/Meshes/SM_fabulous_mushroom_004.SM_fabulous_mushroom_004'"));
    if (DefaultMesh.Succeeded())
    {
        ObstacleMesh->SetStaticMesh(DefaultMesh.Object);
    }

    ObstacleMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 0.75f));
    ObstacleMesh->SetCollisionProfileName(TEXT("BlockAll"));
    ObstacleMesh->SetCanEverAffectNavigation(true);
}

