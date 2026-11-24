#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageableTarget.h"
#include "BreakableCrate.generated.h"


class UStaticMeshComponent;
class USoundBase;

UCLASS()
class BLANKDEMO_API ABreakableCrate : public AActor, public IDamageableTarget
{
    GENERATED_BODY()

public:
    ABreakableCrate();

    virtual void HandleCanHit() override;
private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* Mesh;

    UPROPERTY(EditAnywhere, Category = "Crate")
    int32 Health = 1;

    UPROPERTY(EditAnywhere, Category = "Audio")
    USoundBase* BreakSound = nullptr;

    void BreakCrate();
};

