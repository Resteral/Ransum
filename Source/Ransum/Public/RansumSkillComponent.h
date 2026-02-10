#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RansumSkillData.h"
#include "RansumSaveGame.h"
#include "RansumSkillComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLevelUp, int32, NewLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkillUnlocked, URansumSkillData*, Skill, int32, Level);

USTRUCT(BlueprintType)
struct FSkillEntry
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    URansumSkillData* Skill = nullptr;

    UPROPERTY(BlueprintReadOnly)
    int32 Level = 0;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class RANSUM_API URansumSkillComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	URansumSkillComponent();

protected:
	virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

public:	
    // --- Progression ---
    UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Skills")
    int32 XP = 0;

    UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Skills")
    int32 Level = 1;

    UPROPERTY(Replicated, EditAnywhere, BlueprintReadWrite, Category = "Skills")
    int32 SkillPoints = 0;

    // --- Unlocked Skills ---
    // TMap replication is tricky, let's use Array of Structs for simplicity in BP
    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Skills")
    TArray<FSkillEntry> UnlockedSkills;

    // Computed Stats Cache (Not Replicated, calculated on Authority & pushed to client via RPC or Rep of specific stats? 
    // Actually, if UnlockedSkills is Replicated, Client can recalculate too.)
    TMap<ERansumStatType, float> CachedModifiers;

    // --- Functions ---
    UFUNCTION(BlueprintCallable, Category = "Skills")
    void AddXP(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Skills")
    void TryUnlockSkill(URansumSkillData* Skill);

    UFUNCTION(BlueprintPure, Category = "Skills")
    int32 GetSkillLevel(URansumSkillData* Skill) const;

    UFUNCTION(BlueprintPure, Category = "Skills")
    float GetTotalStatModifier(ERansumStatType StatType) const;

    void RecalculateStats();

    // --- Delegates ---
    UPROPERTY(BlueprintAssignable)
    FOnLevelUp OnLevelUp;
    
    UPROPERTY(BlueprintAssignable)
    FOnSkillUnlocked OnSkillUnlocked;

    // --- Persistence ---
    UFUNCTION(BlueprintCallable, Category = "Persistence")
    FSkillSaveData GetSaveData() const;

    UFUNCTION(BlueprintCallable, Category = "Persistence")
    void LoadSaveData(const FSkillSaveData& Data);

private:
   int32 GetXPForNextLevel() const;
};
