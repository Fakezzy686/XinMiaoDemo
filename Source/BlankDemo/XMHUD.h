#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "XMHUD.generated.h"

UCLASS()
class BLANKDEMO_API AXMHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
