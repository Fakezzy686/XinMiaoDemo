#include "XMGameMode.h"

#include "XMHUD.h"

#include "BreakableCrate.h"
#include "Components/StaticMeshComponent.h"
#include "EnemyCharacter.h"
#include "Engine/Engine.h"
#include "GoalZone.h"
#include "InteractableFridge.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "RangedEnemyCharacter.h"
#include "XMPlayerCharacter.h"

AXMGameMode::AXMGameMode()
{
    DefaultPawnClass = AXMPlayerCharacter::StaticClass();
    HUDClass = AXMHUD::StaticClass();
}

void AXMGameMode::StartPlay()
{
    Super::StartPlay();

    // SpawnPracticeScene();
    // MovePlayerToStart();

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor::Cyan,
            TEXT("Reach the GoalZone to complete the mission. Hold B if stuck."));
    }
}

void AXMGameMode::RegisterTargetCleared()
{
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Target cleared"));
    }
}

void AXMGameMode::HandlePlayerReachedGoal()
{
    if (bMissionComplete)
    {
        return;
    }

    bMissionComplete = true;

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor::Green, TEXT("Mission Complete!"));
    }
}

bool AXMGameMode::AreObjectivesComplete() const
{
    return true;
}

bool AXMGameMode::IsMissionComplete() const
{
    return bMissionComplete;
}
void AXMGameMode::SpawnPracticeScene()
{
    SpawnStaticBlock(FVector(900.f, 0.f, -60.f), FVector(24.f, 3.2f, 0.35f), FLinearColor(0.18f, 0.18f, 0.18f), TEXT("FloatingRoad_Main"));
    SpawnStaticBlock(FVector(-260.f, 0.f, -58.f), FVector(4.f, 4.f, 0.35f), FLinearColor(0.12f, 0.24f, 0.35f), TEXT("StartPad"));

    GetWorld()->SpawnActor<AInteractableFridge>(AInteractableFridge::StaticClass(), FVector(-240.f, 185.f, 55.f), FRotator::ZeroRotator);

    SpawnCrateWall(420.f);

    SpawnStaticBlock(FVector(760.f, -135.f, 25.f), FVector(1.f, 0.45f, 1.25f), FLinearColor(0.75f, 0.75f, 0.2f), TEXT("Obstacle_LeftPost"));
    SpawnStaticBlock(FVector(910.f, 125.f, 25.f), FVector(1.f, 0.45f, 1.25f), FLinearColor(0.75f, 0.75f, 0.2f), TEXT("Obstacle_RightPost"));
    SpawnStaticBlock(FVector(1070.f, 0.f, 18.f), FVector(0.8f, 2.2f, 0.45f), FLinearColor(0.45f, 0.45f, 0.48f), TEXT("LowBarrier"));

    GetWorld()->SpawnActor<AEnemyCharacter>(AEnemyCharacter::StaticClass(), FVector(1180.f, -120.f, 95.f), FRotator::ZeroRotator);
    GetWorld()->SpawnActor<ARangedEnemyCharacter>(ARangedEnemyCharacter::StaticClass(), FVector(1420.f, 135.f, 95.f), FRotator::ZeroRotator);

    SpawnParkourSection();

    GetWorld()->SpawnActor<AGoalZone>(AGoalZone::StaticClass(), FVector(2700.f, 0.f, 10.f), FRotator::ZeroRotator);
}

void AXMGameMode::MovePlayerToStart()
{
    APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn)
    {
        return;
    }

    PlayerPawn->SetActorLocation(FVector(-420.f, 0.f, 90.f));
    PlayerPawn->SetActorRotation(FRotator(0.f, 0.f, 0.f));
}

void AXMGameMode::SpawnCrateWall(float XLocation)
{
    const float YSpacing = 85.f;
    const float ZSpacing = 75.f;

    for (int32 Row = 0; Row < 3; ++Row)
    {
        for (int32 Col = 0; Col < 3; ++Col)
        {
            const FVector Location(
                XLocation,
                (Col - 1) * YSpacing,
                35.f + Row * ZSpacing
            );

            GetWorld()->SpawnActor<ABreakableCrate>(ABreakableCrate::StaticClass(), Location, FRotator::ZeroRotator);
        }
    }
}

void AXMGameMode::SpawnParkourSection()
{
    SpawnStaticBlock(FVector(1760.f, 0.f, -60.f), FVector(3.f, 2.4f, 0.3f), FLinearColor(0.15f, 0.35f, 0.18f), TEXT("Parkour_Entry"));
    SpawnStaticBlock(FVector(1960.f, -115.f, -25.f), FVector(1.5f, 1.1f, 0.28f), FLinearColor(0.15f, 0.38f, 0.22f), TEXT("Parkour_1"));
    SpawnStaticBlock(FVector(2160.f, 95.f, 10.f), FVector(1.35f, 1.0f, 0.28f), FLinearColor(0.15f, 0.42f, 0.25f), TEXT("Parkour_2"));
    SpawnStaticBlock(FVector(2360.f, -75.f, 45.f), FVector(1.25f, 1.0f, 0.28f), FLinearColor(0.15f, 0.46f, 0.28f), TEXT("Parkour_3"));
    SpawnStaticBlock(FVector(2580.f, 0.f, 20.f), FVector(2.f, 2.2f, 0.3f), FLinearColor(0.12f, 0.5f, 0.18f), TEXT("Parkour_Final"));
}

void AXMGameMode::SpawnStaticBlock(const FVector& Location, const FVector& Scale, const FLinearColor& Color, const FName& Name)
{
    AActor* Actor = GetWorld()->SpawnActor<AActor>(AActor::StaticClass(), Location, FRotator::ZeroRotator);
    if (!Actor)
    {
        return;
    }

    Actor->Tags.Add(Name);

    UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(Actor, TEXT("Mesh"));
    Mesh->RegisterComponent();
    Actor->SetRootComponent(Mesh);

    if (UStaticMesh* CubeMesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")))
    {
        Mesh->SetStaticMesh(CubeMesh);
    }

    Mesh->SetWorldScale3D(Scale);
    Mesh->SetCollisionProfileName(TEXT("BlockAll"));

    UMaterialInstanceDynamic* Material = Mesh->CreateAndSetMaterialInstanceDynamic(0);
    if (Material)
    {
        Material->SetVectorParameterValue(TEXT("Color"), Color);
    }
}




