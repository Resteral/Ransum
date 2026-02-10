#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumCityHall.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * City Hall with property registration and government services
 */
UCLASS()
class RANSUM_API ARansumCityHall : public AActor,
                                   public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumCityHall();

protected:
  virtual void BeginPlay() override;

public:
  // Components
  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  UStaticMeshComponent *BuildingMesh;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  UBoxComponent *InteractionVolume;

  UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
  URansumInteriorGenerator *InteriorGenerator;

  // Property Registration
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Hall")
  int32 PropertyRegistrationFee = 100;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "City Hall")
  int32 PropertyTaxRate = 50; // Per day

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Property Functions
  UFUNCTION(BlueprintCallable, Category = "City Hall")
  void RegisterProperty(class ARansumCharacter *PropertyOwner,
                        class ARansumProperty *Property);

  UFUNCTION(BlueprintCallable, Category = "City Hall")
  void PayPropertyTax(class ARansumCharacter *PropertyOwner);

  UFUNCTION(BlueprintCallable, Category = "City Hall")
  void ViewPropertyRecords(class ARansumCharacter *Citizen);

  // Government Services
  UFUNCTION(BlueprintCallable, Category = "City Hall")
  void OpenGovernmentServices(class ARansumCharacter *Citizen);
};
