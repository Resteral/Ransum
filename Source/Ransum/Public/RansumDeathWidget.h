#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumDeathWidget.generated.h"

UCLASS()
class RANSUM_API URansumDeathWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "Ransum|UI")
    void Respawn();
};
