#include "RansumLootContainer.h"
#include "InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumPlayerController.h"

ARansumLootContainer::ARansumLootContainer()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComp"));
    InventoryComponent->Capacity = 10; // Small capacity for bags
}

void ARansumLootContainer::BeginPlay()
{
	Super::BeginPlay();
    
    if (HasAuthority())
    {
        InventoryComponent->OnItemAdded.AddDynamic(this, &ARansumLootContainer::OnInventoryUpdated);
        InventoryComponent->OnItemRemoved.AddDynamic(this, &ARansumLootContainer::OnInventoryUpdated);
    }
}

void ARansumLootContainer::Interact_Implementation(AActor* Interactor)
{
    if (!Interactor) return;

    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (!Char) return;

    if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Char->GetController()))
    {
        PC->Client_OpenLoot(this);
    }
}

void ARansumLootContainer::OnInventoryUpdated(URansumItemData* Item, int32 Quantity)
{
    // Auto destroy if empty?
    if (InventoryComponent && InventoryComponent->Items.Num() == 0)
    {
        // Delay destroy or immediate?
        // Destroy(); 
    }
}
