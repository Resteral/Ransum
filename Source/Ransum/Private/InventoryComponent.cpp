#include "InventoryComponent.h"
#include "Net/UnrealNetwork.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UInventoryComponent, Items);
}

#include "RansumPlayerState.h" // Needed for Hook
#include "RansumQuestComponent.h"

bool UInventoryComponent::AddItem(URansumItemData* Item, int32 Quantity)
{
    if (GetOwnerRole() != ROLE_Authority || !Item || Quantity <= 0) return false;

    // Find or Add
    // This simplified logic assumes items don't stack or that stacking is handled elsewhere,
    // or that the 'Quantity' passed is for a single stack.
    // The original logic handled filling existing stacks and creating new ones up to MaxStack.
    // The new instruction seems to imply a simpler "add to existing or create new" without MaxStack consideration here.
    // Given the instruction, I will implement the provided "Find or Add" logic.

    // Helper to find an existing item (not provided in original, assuming it's a new internal helper or a conceptual step)
    // For now, I'll implement a basic find.
    FInventoryItem* ExistingItem = nullptr;
    for (FInventoryItem& InvItem : Items)
    {
        if (InvItem.ItemData == Item)
        {
            ExistingItem = &InvItem;
            break;
        }
    }

    if (ExistingItem)
    {
        ExistingItem->Quantity += Quantity;
        OnItemAdded.Broadcast(Item, Quantity);
    }
    else
    {
        if (Items.Num() >= Capacity) return false;
        
        int32 Add = FMath::Min(Quantity, Item->MaxStack);
        FInventoryItem NewItem;
        NewItem.ItemData = Item;
        NewItem.Quantity = Add;
        Items.Add(NewItem);
        // Quantity -= Add; // This was in original but effectively unused after this block in the snippet I saw, but good to keep if loop logic existed.
        
        OnItemAdded.Broadcast(Item, Add);
    }
    return true;
}

bool UInventoryComponent::RemoveItem(URansumItemData* Item, int32 Quantity)
{
    if (!Item || Quantity <= 0) return false;
    
    if (!HasItem(Item, Quantity)) return false;

    for (int32 i = Items.Num() - 1; i >= 0; --i)
    {
        if (Items[i].ItemData == Item)
        {
            int32 Remove = FMath::Min(Items[i].Quantity, Quantity);
            Items[i].Quantity -= Remove;
            Quantity -= Remove;
            
            if (Items[i].Quantity <= 0)
            {
                Items.RemoveAt(i);
            }
            
            if (Quantity <= 0) break;
        }
    }
    return true;
}

bool UInventoryComponent::HasItem(URansumItemData* Item, int32 Quantity)
{
    if (!Item) return false;

    int32 Count = 0;
    for (const FInventoryItem& InvItem : Items)
    {
        if (InvItem.ItemData == Item)
        {
            Count += InvItem.Quantity;
        }
    }
    return Count >= Quantity;
}

int32 UInventoryComponent::GetItemQuantity(URansumItemData* Item)
{
    if (!Item) return 0;
    
    int32 Count = 0;
    for (const FInventoryItem& InvItem : Items)
    {
        if (InvItem.ItemData == Item)
        {
            Count += InvItem.Quantity;
        }
    }
    return Count;
}

void UInventoryComponent::RemoveIllegalItems()
{
    if (!GetOwner()->HasAuthority()) return;

    for (int32 i = Items.Num() - 1; i >= 0; i--)
    {
        if (Items[i].ItemData && Items[i].ItemData->bIsIllegal)
        {
            Items.RemoveAt(i);
        }
    }
}
