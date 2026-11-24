// 部分代码由ai编写

#include "BreakableCrate.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "XMGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Sound/SoundBase.h"

ABreakableCrate::ABreakableCrate()
{
    PrimaryActorTick.bCanEverTick = false;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;

    static ConstructorHelpers::FObjectFinder<USoundBase> BreakSoundObj(
        TEXT("/Game/music/爆炸.爆炸")
    );

    if (BreakSoundObj.Succeeded())
    {
        BreakSound = BreakSoundObj.Object;
    }

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CrateMesh(TEXT("/Game/Fantasy_Free/Meshes/SM_box_001.SM_box_001"));
    if (CrateMesh.Succeeded())
    {
        Mesh->SetStaticMesh(CrateMesh.Object);
    }

    Mesh->SetWorldScale3D(FVector(0.75f, 0.75f, 0.75f));
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));
}

void ABreakableCrate::HandleCanHit()
{
    Health--;

    if (Health <= 0)
    {
        BreakCrate();
    }
}

void ABreakableCrate::BreakCrate()
{
    if (BreakSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, BreakSound, GetActorLocation());
    }

    if (AXMGameMode* GameMode = Cast<AXMGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->RegisterTargetCleared();
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("Crate broken"));
    }

    Destroy();
}



