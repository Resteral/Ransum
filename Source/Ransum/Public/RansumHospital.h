#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "RansumHospital.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class URansumInteriorGenerator;

/**
 * Hospital with healing and respawn mechanics
 */
UCLASS()
class RANSUM_API ARansumHospital : public AActor,
                                   public IInteractableInterface {
  GENERATED_BODY()

public:
  ARansumHospital();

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

  // Healing
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hospital")
  float HealingCost = 100.0f;

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hospital")
  float HealAmount = 100.0f; // Full heal

  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hospital")
  FVector RespawnPoint;

  // Pharmacy
  UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hospital|Pharmacy")
  TArray<class URansumItemData *> PharmacyInventory;

  // Interface implementation
  virtual void Interact_Implementation(AActor *Interactor) override;
  virtual FText GetInteractionPrompt_Implementation() override;

  // Healing Functions
  UFUNCTION(BlueprintCallable, Category = "Hospital")
  void HealPatient(class ARansumCharacter *Patient);

  UFUNCTION(BlueprintCallable, Category = "Hospital")
  bool CanAffordHealing(class ARansumCharacter *Patient) const;

  // Pharmacy
  UFUNCTION(BlueprintCallable, Category = "Hospital")
  void OpenPharmacy(class ARansumCharacter *Customer);

  // Respawn
  UFUNCTION(BlueprintCallable, Category = "Hospital",
            meta = (WorldContext = "WorldContextObject"))
  static ARansumHospital *GetNearestHospital(UObject *WorldContextObject,
                                             FVector Location);

  UFUNCTION(BlueprintCallable, Category = "Hospital")
  void RespawnPlayer(class ARansumCharacter *Player);
};
