#include "RansumQuestComponent.h"
#include "Net/UnrealNetwork.h"
#include "RansumPlayerState.h"
#include "RansumSkillComponent.h"

bool FActiveQuest::IsComplete() const
{
    if (!Data) return false;
    if (ObjectiveProgress.Num() != Data->Objectives.Num()) return false;

    for (int32 i = 0; i < Data->Objectives.Num(); i++)
    {
        if (ObjectiveProgress[i] < Data->Objectives[i].CountRequired)
        {
            return false;
        }
    }
    return true;
}

URansumQuestComponent::URansumQuestComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void URansumQuestComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(URansumQuestComponent, ActiveQuests);
    DOREPLIFETIME(URansumQuestComponent, CompletedQuests);
}

void URansumQuestComponent::BeginPlay()
{
	Super::BeginPlay();
}

void URansumQuestComponent::AcceptQuest(URansumQuestData* Quest)
{
    if (GetOwnerRole() != ROLE_Authority || !Quest) return;

    // Check if duplicate
    for (const FActiveQuest& AQ : ActiveQuests)
    {
        if (AQ.Data == Quest) return;
    }
    for (URansumQuestData* CQ : CompletedQuests)
    {
        if (CQ == Quest) return; // Repeatable? For now, no.
    }

    FActiveQuest NewQuest;
    NewQuest.Data = Quest;
    NewQuest.ObjectiveProgress.Init(0, Quest->Objectives.Num());
    ActiveQuests.Add(NewQuest);
    
    // Check if instantaneous completion? (e.g. have item already). 
    // Implementing retroactive checks is complex, skipping for now.
}

void URansumQuestComponent::OnObjectiveUpdate(EObjectiveType Type, FName TargetID, int32 Amount)
{
    if (GetOwnerRole() != ROLE_Authority) return;

    for (int32 i = ActiveQuests.Num() - 1; i >= 0; i--)
    {
        FActiveQuest& Quest = ActiveQuests[i];
        bool bProgressed = false;

        for (int32 j = 0; j < Quest.Data->Objectives.Num(); j++)
        {
            const FQuestObjective& Obj = Quest.Data->Objectives[j];
            if (Obj.Type == Type && Obj.TargetID == TargetID)
            {
                if (Quest.ObjectiveProgress[j] < Obj.CountRequired)
                {
                    Quest.ObjectiveProgress[j] += Amount;
                    bProgressed = true;
                }
            }
        }

        if (bProgressed && Quest.IsComplete())
        {
            CompleteQuest(i);
        }
    }
}

void URansumQuestComponent::CompleteQuest(int32 Index)
{
    if (Index < 0 || Index >= ActiveQuests.Num()) return;

    FActiveQuest& Quest = ActiveQuests[Index];
    URansumQuestData* Data = Quest.Data;
    
    // Rewards
    if (ARansumPlayerState* PS = Cast<ARansumPlayerState>(GetOwner()))
    {
        PS->AddMoney(Data->RewardMoney);
        if (PS->SkillComponent)
        {
            PS->SkillComponent->AddXP(Data->RewardXP);
        }
    }

    CompletedQuests.Add(Data);
    ActiveQuests.RemoveAt(Index);
    OnQuestCompleted.Broadcast(Data);
}

void URansumQuestComponent::OnItemAdded(URansumItemData* Item, int32 Quantity)
{
    if (Item)
    {
        // Assuming TargetID in Quest Data matches Item Name
        OnObjectiveUpdate(EObjectiveType::Collect, Item->GetFName(), Quantity);
    }
}

FQuestSaveData URansumQuestComponent::GetSaveData() const
{
    FQuestSaveData Data;
    
    // Active Quests
    for (const FActiveQuest& AQ : ActiveQuests)
    {
        if (AQ.Data)
        {
            FActiveQuestSaveData AQData;
            AQData.QuestObjPath = AQ.Data->GetPathName();
            AQData.Progress = AQ.ObjectiveProgress;
            Data.ActiveQuests.Add(AQData);
        }
    }
    
    // Completed Quests
    for (URansumQuestData* Q : CompletedQuests)
    {
        if (Q)
        {
            Data.CompletedQuests.Add(Q->GetPathName());
        }
    }
    return Data;
}

void URansumQuestComponent::LoadSaveData(const FQuestSaveData& Data)
{
    ActiveQuests.Empty();
    CompletedQuests.Empty();
    
    // Load Active
    for (const FActiveQuestSaveData& AQData : Data.ActiveQuests)
    {
        URansumQuestData* QData = LoadObject<URansumQuestData>(nullptr, *AQData.QuestObjPath);
        if (QData)
        {
            FActiveQuest NewAQ;
            NewAQ.Data = QData;
            NewAQ.ObjectiveProgress = AQData.Progress;
            
            // Validate Array Size
            if (NewAQ.ObjectiveProgress.Num() != QData->Objectives.Num())
            {
                 NewAQ.ObjectiveProgress.SetNumZeroed(QData->Objectives.Num());
            }
            
            ActiveQuests.Add(NewAQ);
        }
    }
    
    // Load Completed
    for (const FString& Path : Data.CompletedQuests)
    {
         URansumQuestData* QData = LoadObject<URansumQuestData>(nullptr, *Path);
         if (QData)
         {
             CompletedQuests.Add(QData);
         }
    }
}
