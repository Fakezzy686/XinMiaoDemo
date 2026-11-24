#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "XMGameMode.generated.h"

UCLASS()
class BLANKDEMO_API AXMGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AXMGameMode();

    virtual void StartPlay() override;

    void RegisterTargetCleared();
    void HandlePlayerReachedGoal();
    bool AreObjectivesComplete() const;
    bool IsMissionComplete() const;

private:
    bool bMissionComplete = false;

    void SpawnPracticeScene();
    void MovePlayerToStart();
    void SpawnCrateWall(float XLocation);
    void SpawnParkourSection();
    void SpawnStaticBlock(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FName& Name);
};

