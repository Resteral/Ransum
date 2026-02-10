#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RansumMainMenu.generated.h"

/**
 * Main Menu Widget Backend.
 * Handles Hosting, Joining, and Quitting.
 */
UCLASS()
class RANSUM_API URansumMainMenu : public UUserWidget
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "Ransum|UI")
    void HostGame();

    UFUNCTION(BlueprintCallable, Category = "Ransum|UI")
    void JoinGame(FString IPAddress);

    UFUNCTION(BlueprintCallable, Category = "Ransum|UI")
    void QuitGame();
};
