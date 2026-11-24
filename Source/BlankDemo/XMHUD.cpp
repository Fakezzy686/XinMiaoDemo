// 部分代码由ai编写

#include "XMHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "Kismet/GameplayStatics.h"
#include "XMGameMode.h"
#include "XMPlayerCharacter.h"

void AXMHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    const float CenterX = Canvas->ClipX * 0.5f;
    const float CenterY = Canvas->ClipY * 0.5f;
    const float Gap = 5.f;
    const float Length = 14.f;
    const FLinearColor CrosshairColor = FLinearColor::White;

    DrawLine(CenterX - Length, CenterY, CenterX - Gap, CenterY, CrosshairColor, 2.f);
    DrawLine(CenterX + Gap, CenterY, CenterX + Length, CenterY, CrosshairColor, 2.f);
    DrawLine(CenterX, CenterY - Length, CenterX, CenterY - Gap, CrosshairColor, 2.f);
    DrawLine(CenterX, CenterY + Gap, CenterX, CenterY + Length, CrosshairColor, 2.f);

    AXMPlayerCharacter* PlayerCharacter = Cast<AXMPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (PlayerCharacter)
    {
        const int32 CurrentHealth = FMath::Max(0, PlayerCharacter->GetCurrentHealth());
        const int32 MaxHealth = FMath::Max(0, PlayerCharacter->GetMaxHealth());

        const float StartX = 32.f;
        const float StartY = 22.f;
        const float BoxSize = 22.f;
        const float BoxGap = 8.f;

        for (int32 Index = 0; Index < MaxHealth; ++Index)
        {
            const float X = StartX + Index * (BoxSize + BoxGap);
            const float Y = StartY;

            DrawRect(FLinearColor(0.12f, 0.f, 0.f, 0.85f), X - 2.f, Y - 2.f, BoxSize + 4.f, BoxSize + 4.f);

            if (Index < CurrentHealth)
            {
                DrawRect(FLinearColor(0.95f, 0.02f, 0.02f, 1.f), X, Y, BoxSize, BoxSize);
            }
            else
            {
                DrawRect(FLinearColor(0.22f, 0.02f, 0.02f, 0.55f), X, Y, BoxSize, BoxSize);
            }
        }
    }
    if (PlayerCharacter && PlayerCharacter->IsDefeated())
    {
        const FString FailText = TEXT("MISSION FAILED");
        const FString RestartText = TEXT("HOLD B TO RESTART");
        const float FailScale = 3.8f;
        const float RestartScale = 1.9f;

        float FailWidth = 0.f;
        float FailHeight = 0.f;
        Canvas->StrLen(GEngine->GetLargeFont(), FailText, FailWidth, FailHeight);
        FailWidth *= FailScale;
        FailHeight *= FailScale;

        float RestartWidth = 0.f;
        float RestartHeight = 0.f;
        Canvas->StrLen(GEngine->GetMediumFont(), RestartText, RestartWidth, RestartHeight);
        RestartWidth *= RestartScale;
        RestartHeight *= RestartScale;

        DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.62f), 0.f, CenterY - 130.f, Canvas->ClipX, 260.f);
        DrawText(FailText, FLinearColor(1.f, 0.05f, 0.03f, 1.f), CenterX - FailWidth * 0.5f, CenterY - 88.f, GEngine->GetLargeFont(), FailScale, false);
        DrawText(RestartText, FLinearColor(1.f, 1.f, 1.f, 1.f), CenterX - RestartWidth * 0.5f, CenterY + 34.f, GEngine->GetMediumFont(), RestartScale, false);
    }

    AXMGameMode* GameMode = Cast<AXMGameMode>(UGameplayStatics::GetGameMode(this));
    if (GameMode && GameMode->IsMissionComplete())
    {
        const FString WinText = TEXT("MISSION COMPLETE");
        const float TextScale = 4.2f;
        float TextWidth = 0.f;
        float TextHeight = 0.f;
        Canvas->StrLen(GEngine->GetLargeFont(), WinText, TextWidth, TextHeight);
        TextWidth *= TextScale;
        TextHeight *= TextScale;

        const float TextX = CenterX - TextWidth * 0.5f;
        const float TextY = CenterY - TextHeight * 0.5f;

        DrawRect(FLinearColor(0.f, 0.f, 0.f, 0.55f), 0.f, CenterY - 95.f, Canvas->ClipX, 190.f);
        DrawText(WinText, FLinearColor(0.1f, 1.f, 0.18f, 1.f), TextX, TextY, GEngine->GetLargeFont(), TextScale, false);
    }
}



