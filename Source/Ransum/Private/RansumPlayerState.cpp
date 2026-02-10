#include "RansumPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "InventoryComponent.h"
#include "RansumSkillComponent.h"
#include "RansumQuestComponent.h"
#include "RansumSkillComponent.h"
#include "RansumQuestComponent.h"
#include "RansumCharacter.h"
#include "RansumProperty.h"

ARansumPlayerState::ARansumPlayerState()
{
    bReplicates = true;

    // Initialize Components
    SkillComponent = CreateDefaultSubobject<URansumSkillComponent>(TEXT("SkillComponent"));
    QuestComponent = CreateDefaultSubobject<URansumQuestComponent>(TEXT("QuestComponent"));
    
    // Initialize Reputation (Example: 3 factions)
    ReputationValues.Init(0, 3);

    // Set replication frequency if needed, defaults are usually fine for now
    SetNetUpdateFrequency(10.0f);
}

void ARansumPlayerState::BeginPlay()
{
    Super::BeginPlay();
}

void ARansumPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ARansumPlayerState, Money);
    DOREPLIFETIME(ARansumPlayerState, WantedLevel);
    DOREPLIFETIME(ARansumPlayerState, ReputationValues);
    DOREPLIFETIME(ARansumPlayerState, OwnedProperties);
}

void ARansumPlayerState::RegisterProperty(ARansumProperty* NewProperty)
{
    if (HasAuthority() && NewProperty)
    {
        if (!OwnedProperties.Contains(NewProperty))
        {
            OwnedProperties.Add(NewProperty);
            UE_LOG(LogTemp, Log, TEXT("Property %s registered to PlayerState %s"), *NewProperty->GetName(), *GetPlayerName());
        }
    }
}

void ARansumPlayerState::ModifyReputation(ERansumFaction Faction, int32 Amount)
{
    if (HasAuthority())
    {
        uint8 Index = (uint8)Faction;
        // Ensure size
        if (ReputationValues.Num() <= Index)
        {
            ReputationValues.SetNum(Index + 1);
        }
        
        ReputationValues[Index] += Amount;
    }
}

int32 ARansumPlayerState::GetReputation(ERansumFaction Faction) const
{
    uint8 Index = (uint8)Faction;
    if (ReputationValues.IsValidIndex(Index))
    {
        return ReputationValues[Index];
    }
    return 0;
}

void ARansumPlayerState::SetWantedLevel(int32 NewLevel)
{
    if (HasAuthority())
    {
        WantedLevel = NewLevel;
    }
}

void ARansumPlayerState::AddMoney(int32 Amount)
{
    if (HasAuthority())
    {
        Money += Amount;
    }
}

bool ARansumPlayerState::RemoveMoney(int32 Amount)
{
    if (HasAuthority() && Money >= Amount)
    {
        Money -= Amount;
        return true;
    }
    return false;
}

int32 ARansumPlayerState::GetMoney() const
{
    return Money;
}

void ARansumPlayerState::SaveProgress(URansumSaveGame* SaveObject)
{
    if (!SaveObject) return;

    FPlayerSaveData Data;
    Data.Money = Money;
    Data.Skills = SkillComponent->GetSaveData();
    Data.Quests = QuestComponent->GetSaveData();

    // Inventory from Pawn
    if (APawn* MyPawn = GetPawn())
    {
        if (ARansumCharacter* MyChar = Cast<ARansumCharacter>(MyPawn))
        {
             if (UInventoryComponent* Inv = MyChar->GetInventoryComponent())
             {
                 for (const FInventoryItem& Item : Inv->Items)
                 {
                     if (Item.ItemData)
                     {
                         FInventoryEntrySaveData InvData;
                         InvData.ItemAssetPath = Item.ItemData->GetPathName();
                         InvData.Quantity = Item.Quantity;
                         Data.Inventory.Add(InvData);
                     }
                 }
             }
        }
    }

    // Save using PlayerName or UniqueId
    // For simplicity using PlayerName or "Player0" for single player
    FString SaveKey = GetPlayerName();
    if (SaveKey.IsEmpty()) SaveKey = "Player";
    
    SaveObject->SavedPlayers.Add(SaveKey, Data);
}

void ARansumPlayerState::LoadProgress(URansumSaveGame* SaveObject)
{
    if (!SaveObject) return;
    
    FString SaveKey = GetPlayerName();
    if (SaveKey.IsEmpty()) SaveKey = "Player";

    if (SaveObject->SavedPlayers.Contains(SaveKey))
    {
        const FPlayerSaveData& Data = SaveObject->SavedPlayers[SaveKey];
        
        Money = Data.Money;
        SkillComponent->LoadSaveData(Data.Skills);
        QuestComponent->LoadSaveData(Data.Quests);
        
        // Inventory
        if (APawn* MyPawn = GetPawn())
        {
            if (ARansumCharacter* MyChar = Cast<ARansumCharacter>(MyPawn))
            {
                 if (UInventoryComponent* Inv = MyChar->GetInventoryComponent())
                 {
                     Inv->Items.Empty();
                     for (const FInventoryEntrySaveData& InvData : Data.Inventory)
                     {
                         URansumItemData* Item = LoadObject<URansumItemData>(nullptr, *InvData.ItemAssetPath);
                         if (Item)
                         {
                             FInventoryItem NewItem;
                             NewItem.ItemData = Item;
                             NewItem.Quantity = InvData.Quantity;
                             Inv->Items.Add(NewItem);
                         }
                     }
                 }
            }
        }
    }
}
