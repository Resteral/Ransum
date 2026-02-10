#include "RansumMerchant.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"

ARansumMerchant::ARansumMerchant()
{
	PrimaryActorTick.bCanEverTick = false;
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;
}

#include "RansumPlayerController.h"

void ARansumMerchant::Interact_Implementation(AActor* Interactor)
{
    if (!Interactor) return;

    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (!Char) return;

    if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Char->GetController()))
    {
        PC->Client_OpenShop(this);
    }
}
