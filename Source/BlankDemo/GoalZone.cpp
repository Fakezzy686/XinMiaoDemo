// 部分代码由ai编写

#include "GoalZone.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"
#include "XMGameMode.h"
#include "XMPlayerCharacter.h"

AGoalZone::AGoalZone()
{
    PrimaryActorTick.bCanEverTick = false;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        Mesh->SetStaticMesh(CubeMesh.Object);
    }

    Mesh->SetWorldScale3D(FVector(2.5f, 3.5f, 0.25f));
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));

    GoalTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("GoalTrigger"));
    GoalTrigger->SetupAttachment(RootComponent);
    GoalTrigger->SetBoxExtent(FVector(260.f, 360.f, 140.f));
    GoalTrigger->SetRelativeLocation(FVector(0.f, 0.f, 90.f));
    GoalTrigger->SetCollisionProfileName(TEXT("Trigger"));
    GoalTrigger->OnComponentBeginOverlap.AddDynamic(this, &AGoalZone::OnBeginOverlap);
}

void AGoalZone::OnBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (!Cast<AXMPlayerCharacter>(OtherActor))
    {
        return;
    }

    if (AXMGameMode* GameMode = Cast<AXMGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->HandlePlayerReachedGoal();
    }
}

