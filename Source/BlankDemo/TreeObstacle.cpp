#include "TreeObstacle.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

ATreeObstacle::ATreeObstacle()
{
    PrimaryActorTick.bCanEverTick = false;

    ObstacleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObstacleMesh"));
    RootComponent = ObstacleMesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("/Script/Engine.StaticMesh'/Game/Fantasy_Free/Meshes/SM_fabulous_tree_001.SM_fabulous_tree_001'"));
    if (DefaultMesh.Succeeded())
    {
        ObstacleMesh->SetStaticMesh(DefaultMesh.Object);
    }

    ObstacleMesh->SetRelativeScale3D(FVector(0.8f, 0.8f, 2.8f));
    ObstacleMesh->SetCollisionProfileName(TEXT("BlockAll"));
    ObstacleMesh->SetCanEverAffectNavigation(true);
}

