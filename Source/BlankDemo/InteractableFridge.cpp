#include "InteractableFridge.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "UObject/ConstructorHelpers.h"
#include "XMPlayerCharacter.h"

AInteractableFridge::AInteractableFridge()
{
    PrimaryActorTick.bCanEverTick = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = Mesh;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Script/Engine.StaticMesh'/Game/Fab/Stylized_Fridge/stylized_fridge/StaticMeshes/Cube_021_fridge_3_0.Cube_021_fridge_3_0'"));
    if (CubeMesh.Succeeded())
    {
        Mesh->SetStaticMesh(CubeMesh.Object);
    }

    Mesh->SetRelativeScale3D(FVector(0.8f, 0.55f, 1.6f));
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));

    InteractionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionBox"));
    InteractionBox->SetupAttachment(RootComponent);
    InteractionBox->SetBoxExtent(FVector(180.f, 180.f, 150.f));
    InteractionBox->SetCollisionProfileName(TEXT("Trigger"));
    InteractionBox->OnComponentBeginOverlap.AddDynamic(this, &AInteractableFridge::OnBeginOverlap);
    InteractionBox->OnComponentEndOverlap.AddDynamic(this, &AInteractableFridge::OnEndOverlap);
}

void AInteractableFridge::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!bAbsorbed)
    {
        AddActorWorldRotation(FRotator(0.f, IdleRotationSpeed * DeltaSeconds, 0.f));
    }
}

void AInteractableFridge::Absorb(AActor* AttachParent)
{
    bAbsorbed = true;
    SetActorEnableCollision(false);

    if (AttachParent)
    {
        AttachToActor(AttachParent, FAttachmentTransformRules::KeepWorldTransform);
        SetActorRelativeLocation(FVector(0.f, 0.f, -10.f));
        SetActorRelativeRotation(AbsorbedRelativeRotation);
        SetActorRelativeScale3D(FVector(0.3f, 0.3f, 0.3f));
    }

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Fridge absorbed"));
    }
}

void AInteractableFridge::PlayShootDoorAnimation()
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 0.5f, FColor::Cyan, TEXT("Coke fired"));
    }
}

void AInteractableFridge::OnBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (AXMPlayerCharacter* Character = Cast<AXMPlayerCharacter>(OtherActor))
    {
        Character->NotifyNearbyFridge(this);
    }
}

void AInteractableFridge::OnEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (AXMPlayerCharacter* Character = Cast<AXMPlayerCharacter>(OtherActor))
    {
        Character->ClearNearbyFridge(this);
    }
}



