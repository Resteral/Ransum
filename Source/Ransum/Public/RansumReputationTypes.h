#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "RansumReputationTypes.generated.h"

UENUM(BlueprintType)
enum class ERansumFaction : uint8
{
    Civilian UMETA(DisplayName = "Civilian"),
    Police UMETA(DisplayName = "Police"),
    Cartel UMETA(DisplayName = "Cartel"),
    Government UMETA(DisplayName = "Government")
};
