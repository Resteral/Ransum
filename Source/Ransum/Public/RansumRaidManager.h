#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RansumRaidManager.generated.h"

class ARansumProperty;

UCLASS()
class RANSUM_API ARansumRaidManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ARansumRaidManager();

    // Configuration
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Raid")
    TSubclassOf<class APawn> RaiderClass;

    // Logic
    UFUNCTION(BlueprintCallable, Category = "Raid")
    void StartRaid(ARansumProperty* TargetProperty, int32 Difficulty);

    UFUNCTION(BlueprintCallable, Category = "Raid")
    void EndRaid(bool bSuccess);

    UFUNCTION()
    void OnRaiderKilled(AController* Killer);

    // active raid state
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    bool bRaidActive;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    ARansumProperty* ActiveRaidProperty;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    int32 RaidersRemaining;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Raid")
    int32 TotalRaiders;

protected:
    virtual void BeginPlay() override;

    void SpawnRaider(FVector TargetLocation, ARansumProperty* RaidTargetProperty);
};
