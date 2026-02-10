#include "RansumProperty.h"
#include "Components/BoxComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "RansumCharacter.h"
#include "Net/UnrealNetwork.h"
#include "RansumGameMode.h"
#include "RansumRaidManager.h"
#include "RansumGameMode.h"
#include "RansumRaidManager.h"
#include "RansumPlayerState.h"

ARansumProperty::ARansumProperty()
{
	PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    BoundsComp = CreateDefaultSubobject<UBoxComponent>(TEXT("BoundsComp"));
    BoundsComp->SetupAttachment(RootComponent);
    BoundsComp->SetBoxExtent(FVector(200, 200, 200));
    BoundsComp->SetCollisionProfileName(TEXT("Trigger"));

    Price = 500;
    PropertyName = FText::FromString("Small Apartment");
    OwnerName = TEXT("");
    CurrentHeat = 0.0f; // Initialize CurrentHeat
    MaxHeat = 100.0f; // Initialize MaxHeat
}

void ARansumProperty::BeginPlay()
{
	Super::BeginPlay();
}

void ARansumProperty::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(ARansumProperty, OwnerName);
    DOREPLIFETIME(ARansumProperty, CurrentHeat);
    DOREPLIFETIME(ARansumProperty, Health);
}

float ARansumProperty::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (Health <= 0.0f) return 0.0f;

    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    
    // Only Raiders damage property? Or anyone?
    // Let's say anyone for now, so players can grieve/test.
    
    Health -= ActualDamage;
    UE_LOG(LogTemp, Log, TEXT("Property %s took %f Damage. Health: %f"), *GetName(), ActualDamage, Health);

    if (Health <= 0.0f)
    {
        OnPropertyDestroyed();
    }

    return ActualDamage;
}

void ARansumProperty::OnPropertyDestroyed()
{
    UE_LOG(LogTemp, Error, TEXT("Property %s DESTROYED!"), *GetName());
    
    // Notify Raid Manager used?
    // We need to find the RaidManager and tell it "We lost".
    // Or just broadcast a delegate?
    
    if (UWorld* World = GetWorld())
    {
        // Bad dependency practice but quick fix: Find GameMode or Manager
        // Ideally we have a pointer to RaidManager or GM handles this via checking property health.
        // Let's use GameMode.
        if (ARansumGameMode* GM = Cast<ARansumGameMode>(World->GetAuthGameMode()))
        {
             if (GM->RaidManager)
             {
                 GM->RaidManager->EndRaid(false); // Success = false
             }
        }
    }
    
    // Visuals: Explosion?
    // For now, maybe reset health or unbind owner?
    // OwnerName = ""; // Loss of ownership?
}

void ARansumProperty::AddHeat(float Amount)
{
    if (!HasAuthority()) return;

    CurrentHeat += Amount;
    if (CurrentHeat >= MaxHeat)
    {
        TriggerRaid();
        CurrentHeat = 0.0f; // Reset heat? Or keep high until Raid ends?
        // Resetting ensures we don't spam triggers immediately, assuming Raid clears enemies.
    }
}

void ARansumProperty::TriggerRaid()
{
    // Only trigger if owned
    if (OwnerName.IsEmpty()) return;

    if (ARansumGameMode* GM = GetWorld()->GetAuthGameMode<ARansumGameMode>())
    {
        if (GM->RaidManager)
        {
            GM->RaidManager->StartRaid(this, 1); // Default difficulty 1
        }
    }
}

void ARansumProperty::Interact_Implementation(AActor* Interactor)
{
    ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor);
    if (!Char) return;

    if (OwnerName.IsEmpty())
    {
        // Buy Logic
        TryPurchase(Char);
    }
    else
    {
        // Already Owned
        // If owner is us?
        if (ARansumPlayerState* PS = Char->GetPlayerState<ARansumPlayerState>())
        {
            if (PS->GetPlayerName() == OwnerName)
            {
                UE_LOG(LogTemp, Log, TEXT("Welcome Home, %s!"), *OwnerName);
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("This property belongs to %s."), *OwnerName);
            }
        }
    }
}

FText ARansumProperty::GetInteractionPrompt_Implementation()
{
    if (OwnerName.IsEmpty())
    {
        return FText::Format(FText::FromString("Buy {0} for ${1}"), PropertyName, Price);
    }
    else
    {
        return FText::Format(FText::FromString("Owned by {0}"), FText::FromString(OwnerName));
    }
}

void ARansumProperty::TryPurchase(ARansumCharacter* Buyer)
{
    if (!HasAuthority() || !Buyer) return;

    ARansumPlayerState* PS = Buyer->GetPlayerState<ARansumPlayerState>();
    if (PS)
    {
        if (PS->GetMoney() >= Price)
        {
            PS->RemoveMoney(Price);
            OwnerName = PS->GetPlayerName();
            
            // Register execution
            PS->RegisterProperty(this);

            // Force update locally? Rep will handle it
            OnRep_OwnerName(); 
            
            UE_LOG(LogTemp, Log, TEXT("Property Purchased by %s"), *OwnerName);
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("Not enough money!"));
        }
    }
}

void ARansumProperty::OnRep_OwnerName()
{
    // Visual update logic (change sign color?)
}
