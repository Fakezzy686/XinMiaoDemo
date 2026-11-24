#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DamageableTarget.generated.h"

UINTERFACE(MinimalAPI)
class UDamageableTarget : public UInterface
{
    GENERATED_BODY()
};

class BLANKDEMO_API IDamageableTarget
{
    GENERATED_BODY()

public:
    virtual void HandleCanHit() = 0;
};
