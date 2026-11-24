#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MushroomObstacle.generated.h"

class UStaticMeshComponent;

UCLASS()
class BLANKDEMO_API AMushroomObstacle : public AActor
{
    GENERATED_BODY()

public:
    AMushroomObstacle();

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* ObstacleMesh;
};

