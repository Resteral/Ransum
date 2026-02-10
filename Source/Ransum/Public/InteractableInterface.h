#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

// Forward declaration
class AActor;

// This class does not need to be modified.
UINTERFACE(Blueprintable)
class UInteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface for actors that can be interacted with by the player.
 */
/**
 * Interface for actors that can be interacted with by the player.
 */
class RANSUM_API IInteractableInterface
{
	GENERATED_BODY()

public:
	// The function called when the player presses the Interact key
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(AActor* Interactor);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	FText GetInteractionPrompt();
};
