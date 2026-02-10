#include "RansumPlant.h"
#include "Net/UnrealNetwork.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "InventoryComponent.h"
#include "RansumItemData.h"

ARansumPlant::ARansumPlant()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    CurrentStage = EPlantStage::Seed;
}

void ARansumPlant::BeginPlay()
{
	Super::BeginPlay();

    if (HasAuthority())
    {
        // Start growing
        GetWorld()->GetTimerManager().SetTimer(GrowthTimerHandle, this, &ARansumPlant::AdvanceStage, GrowthTime, true);
    }
}

void ARansumPlant::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumPlant, CurrentStage);
}

void ARansumPlant::AdvanceStage()
{
    if (CurrentStage == EPlantStage::Harvestable)
    {
        GetWorld()->GetTimerManager().ClearTimer(GrowthTimerHandle);
        return;
    }

    // Simple state machine
    switch (CurrentStage)
    {
    case EPlantStage::Seed:
        CurrentStage = EPlantStage::Vegetative;
        break;
    case EPlantStage::Vegetative:
        CurrentStage = EPlantStage::Flowering;
        break;
    case EPlantStage::Flowering:
        CurrentStage = EPlantStage::Harvestable;
        CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp")); // Just ensuring we have the ptr, visuals updated in OnRep
        break;
    }
    
    // Force OnRep on server for visuals
    OnRep_CurrentStage();
}

void ARansumPlant::OnRep_CurrentStage()
{
    // Update visuals based on stage (Scale for now)
    float Scale = 0.2f;
    switch (CurrentStage)
    {
    case EPlantStage::Seed: Scale = 0.2f; break;
    case EPlantStage::Vegetative: Scale = 0.5f; break;
    case EPlantStage::Flowering: Scale = 0.8f; break;
    case EPlantStage::Harvestable: Scale = 1.0f; break;
    }
    SetActorScale3D(FVector(Scale));
}

FText ARansumPlant::GetInteractionPrompt_Implementation()
{
    if (CurrentStage == EPlantStage::Harvestable)
    {
        return NSLOCTEXT("Ransum", "HarvestPrompt", "Harvest");
    }
    return FText::Format(NSLOCTEXT("Ransum", "GrowingPrompt", "Growing... ({0})"), UEnum::GetDisplayValueAsText(CurrentStage));
}

void ARansumPlant::Interact_Implementation(AActor* Interactor)
{
    if (CurrentStage != EPlantStage::Harvestable) return;
    if (!HasAuthority()) return; // Server only interaction logic

    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (Char && HarvestItem)
    {
        UInventoryComponent* Inv = Char->GetInventoryComponent(); // Using the accessor we made earlier
        if (Inv)
        {
            if (Inv->AddItem(HarvestItem, 1))
            {
                Destroy();
            }
        }
    }
}
