#include "RansumContainer.h"
#include "Components/StaticMeshComponent.h"
#include "InventoryComponent.h"
#include "RansumCharacter.h"

ARansumContainer::ARansumContainer()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    SetReplicateMovement(true); // Physical objects need movement replication

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetSimulatePhysics(true); // By default, boxes are physical
    MeshComp->SetCollisionProfileName(TEXT("PhysicsActor"));
    RootComponent = MeshComp;

    InventoryComp = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComp"));
    InventoryComp->SetIsReplicated(true);
    InventoryComp->Capacity = 20; // Large capacity
}

void ARansumContainer::BeginPlay()
{
	Super::BeginPlay();
}

FText ARansumContainer::GetInteractionPrompt_Implementation()
{
    return NSLOCTEXT("Ransum", "ContainerPrompt", "Pickup / Open");
}

void ARansumContainer::Interact_Implementation(AActor* Interactor)
{
    if (!HasAuthority()) return;

    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (Char)
    {
        // If player is not carrying anything, pick this up
        if (!Char->bIsCarrying)
        {
            Char->PickupObject(this);
        }
        else
        {
            // If already carrying something, maybe just print info or swap?
            // For now, do nothing or debug log
            UE_LOG(LogTemp, Warning, TEXT("Player already carrying something!"));
        }
    }
}
