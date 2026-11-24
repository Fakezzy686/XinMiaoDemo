#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableFridge.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class BLANKDEMO_API AInteractableFridge : public AActor
{
    GENERATED_BODY()

public:
    AInteractableFridge();

    virtual void Tick(float DeltaSeconds) override;

    void Absorb(AActor* AttachParent);
    void PlayShootDoorAnimation();

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* Mesh;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* InteractionBox;

    UPROPERTY(EditAnywhere, Category = "Fridge")
    float IdleRotationSpeed = 45.f;

    UPROPERTY(EditAnywhere, Category = "Fridge")
    FRotator AbsorbedRelativeRotation = FRotator(0.f, -90.f, 90.f);

    bool bAbsorbed = false;

    UFUNCTION()
    void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};

