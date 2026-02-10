#include "RansumTrap.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "RansumPlayerState.h"
#include "Net/UnrealNetwork.h"

ARansumTrap::ARansumTrap()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    TriggerComp = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerComp"));
    TriggerComp->SetupAttachment(MeshComp);
    TriggerComp->SetBoxExtent(FVector(50.f));
}

void ARansumTrap::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumTrap, OwningPlayerState);
}

void ARansumTrap::BeginPlay()
{
	Super::BeginPlay();
	if (HasAuthority())
    {
        TriggerComp->OnComponentBeginOverlap.AddDynamic(this, &ARansumTrap::OnOverlapBegin);
    }
}

void ARansumTrap::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!HasAuthority() || !OtherActor) return;
    if (OtherActor == this) return;

    // Check Ownership
    if (OwningPlayerState)
    {
         if (APawn* P = Cast<APawn>(OtherActor))
         {
             if (P->GetPlayerState() == OwningPlayerState) return; // Don't trap owner
         }
    }

    // Apply Effect
    UGameplayStatics::ApplyDamage(OtherActor, TrapDamage, nullptr, this, UDamageType::StaticClass());

    if (bTrapsTarget)
    {
        if (ARansumCharacter* Char = Cast<ARansumCharacter>(OtherActor))
        {
            // Simple slow for now? Or root?
            // Char->GetCharacterMovement()->MaxWalkSpeed = 0;
            // Need a "Status Effect" system properly, but for now just damage.
        }
    }

    if (bConsumeOnTrigger)
    {
        Destroy();
    }
}
