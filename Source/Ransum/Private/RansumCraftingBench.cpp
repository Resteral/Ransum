#include "RansumCraftingBench.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "RansumPlayerController.h"

ARansumCraftingBench::ARansumCraftingBench()
{
	PrimaryActorTick.bCanEverTick = false;
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;
}

void ARansumCraftingBench::Interact_Implementation(AActor* Interactor)
{
    if (!Interactor) return;

    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (!Char) return;

    if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Char->GetController()))
    {
        PC->Client_OpenCrafting(this);
    }
}
