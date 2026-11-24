#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyFloorActor.generated.h"

class UStaticMeshComponent;

UCLASS()
class BLANKDEMO_API AMyFloorActor : public AActor
{
    GENERATED_BODY()

public:
    AMyFloorActor();

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* FloorMeshComp;

    UPROPERTY(EditAnywhere, Category = "Floor")
    FVector FloorScale = FVector(12.f, 12.f, 0.15f);
};
