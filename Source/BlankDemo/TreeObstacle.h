#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TreeObstacle.generated.h"

class UStaticMeshComponent;

UCLASS()
class BLANKDEMO_API ATreeObstacle : public AActor
{
    GENERATED_BODY()

public:
    ATreeObstacle();

private:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* ObstacleMesh;
};

