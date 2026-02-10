#include "RansumSkillComponent.h"
#include "Net/UnrealNetwork.h"
#include "RansumPlayerState.h"
#include "RansumCharacter.h"


URansumSkillComponent::URansumSkillComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void URansumSkillComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(URansumSkillComponent, XP);
    DOREPLIFETIME(URansumSkillComponent, Level);
    DOREPLIFETIME(URansumSkillComponent, SkillPoints);
    DOREPLIFETIME(URansumSkillComponent, UnlockedSkills);
}

void URansumSkillComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URansumSkillComponent::AddXP(int32 Amount)
{
    if (GetOwnerRole() != ROLE_Authority) return;

    XP += Amount;
    
    // Check Level Up
    while (XP >= GetXPForNextLevel())
    {
        XP -= GetXPForNextLevel();
        Level++;
        SkillPoints++;
        OnLevelUp.Broadcast(Level);
    }
}

int32 URansumSkillComponent::GetXPForNextLevel() const
{
    return Level * 1000; // Simple linear curve
}

void URansumSkillComponent::TryUnlockSkill(URansumSkillData* Skill)
{
    if (GetOwnerRole() != ROLE_Authority || !Skill) return;
    if (SkillPoints <= 0) return;

    // Check Prerequisites
    if (Skill->ParentSkill)
    {
        if (GetSkillLevel(Skill->ParentSkill) < 1)
        {
             // Parent not unlocked
             return;
        }
    }

    // Check Current Level
    int32 Current = GetSkillLevel(Skill);
    if (Current >= Skill->MaxLevel) return;

    // Apply
    SkillPoints--;
    
    // Find entry or Add
    bool bFound = false;
    for (FSkillEntry& Entry : UnlockedSkills)
    {
        if (Entry.Skill == Skill)
        {
            Entry.Level++;
            bFound = true;
            OnSkillUnlocked.Broadcast(Skill, Entry.Level);
            break;
        }
    }
    
    if (!bFound)
    {
        FSkillEntry NewEntry;
        NewEntry.Skill = Skill;
        NewEntry.Level = 1;
        UnlockedSkills.Add(NewEntry);
        OnSkillUnlocked.Broadcast(Skill, 1);
    }
}

int32 URansumSkillComponent::GetSkillLevel(URansumSkillData* Skill) const
{
    for (const FSkillEntry& Entry : UnlockedSkills)
    {
        if (Entry.Skill == Skill)
        {
            return Entry.Level;
        }
    }
    return 0;
}

void URansumSkillComponent::RecalculateStats()
{
    CachedModifiers.Empty();

    for (const FSkillEntry& Entry : UnlockedSkills)
    {
        if (Entry.Skill && Entry.Level > 0)
        {
            // Apply modifiers times level? Or just once if unlock?
            // Usually passive stats scale with level. 
            // If Modifiers are "Per Level", then multiply.
            // If Modifiers are "Total", this data structure might be simple.
            // Let's assume Modifiers are "Base Value" and we simply sum them up.
            // If we want leveling scaling, we'd need Multiplier * Level. 
            // For now, let's just Sum the Map values.
            
            for (const auto& Mod : Entry.Skill->Modifiers)
            {
                ERansumStatType Type = Mod.Key;
                float Val = Mod.Value;
                
                // If existing, add
                if (CachedModifiers.Contains(Type))
                {
                    CachedModifiers[Type] += Val;
                }
                else
                {
                    CachedModifiers.Add(Type, Val);
                }
            }
        }
    }

    // Notify Owner to apply them?
    // Notify Character to apply them
    if (ARansumPlayerState* PS = Cast<ARansumPlayerState>(GetOwner()))
    {
        if (APawn* P = PS->GetPawn())
        {
             if (ARansumCharacter* Char = Cast<ARansumCharacter>(P))
             {
                 Char->ApplyStats();
             }
        }
    }
}

float URansumSkillComponent::GetTotalStatModifier(ERansumStatType StatType) const
{
    if (CachedModifiers.Contains(StatType))
    {
        return CachedModifiers[StatType];
    }
    return 0.0f; 
}



FSkillSaveData URansumSkillComponent::GetSaveData() const
{
    FSkillSaveData Data;
    Data.XP = XP;
    Data.Level = Level;
    Data.SkillPoints = SkillPoints;
    
    for (const FSkillEntry& Entry : UnlockedSkills)
    {
        if (Entry.Skill)
        {
            Data.UnlockedSkills.Add(Entry.Skill->GetPathName(), Entry.Level);
        }
    }
    return Data;
}

void URansumSkillComponent::LoadSaveData(const FSkillSaveData& Data)
{
    XP = Data.XP;
    Level = Data.Level;
    SkillPoints = Data.SkillPoints;
    
    // Clear and Rebuild
    UnlockedSkills.Empty();
    for (const auto& Pair : Data.UnlockedSkills)
    {
        URansumSkillData* Skill = LoadObject<URansumSkillData>(nullptr, *Pair.Key);
        if (Skill)
        {
             FSkillEntry NewEntry;
             NewEntry.Skill = Skill;
             NewEntry.Level = Pair.Value;
             UnlockedSkills.Add(NewEntry);
        }
    }
}
