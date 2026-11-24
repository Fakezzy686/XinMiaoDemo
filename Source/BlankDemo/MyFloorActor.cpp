#include "MyFloorActor.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AMyFloorActor::AMyFloorActor()
{
    PrimaryActorTick.bCanEverTick = false;

    FloorMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FloorMesh"));
    RootComponent = FloorMeshComp;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        FloorMeshComp->SetStaticMesh(CubeMesh.Object);
    }

    FloorMeshComp->SetRelativeScale3D(FloorScale);
    FloorMeshComp->SetMaterial(0, nullptr);
    FloorMeshComp->SetCollisionProfileName(TEXT("BlockAll"));
    FloorMeshComp->SetCanEverAffectNavigation(true);
    FloorMeshComp->SetMobility(EComponentMobility::Static);

    SetCanBeDamaged(false);
}
