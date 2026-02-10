#include "RansumTrader.h"
#include "RansumCharacter.h"
#include "RansumPlayerState.h"
#include "InventoryComponent.h"
#include "RansumItemData.h"
#include "RansumPlayerController.h"
#include "RansumAPISubsystem.h"
#include "Kismet/GameplayStatics.h"

ARansumTrader::ARansumTrader()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ARansumTrader::BeginPlay()
{
	Super::BeginPlay();

    // Connect to Dark Web
    if (UGameInstance* GI = GetGameInstance())
    {
        if (URansumAPISubsystem* API = GI->GetSubsystem<URansumAPISubsystem>())
        {
            API->OnMarketPricesReceived.AddDynamic(this, &ARansumTrader::OnMarketPricesReceived);
            
            // Trigger Fetch (In a real game, maybe central manager does this once, not every trader)
            // But for testing:
            API->FetchMarketPrices();
        }
    }
}

FText ARansumTrader::GetInteractionPrompt_Implementation()
{
	return NSLOCTEXT("Ransum", "TraderPrompt", "Trade");
}

void ARansumTrader::Interact_Implementation(AActor* Interactor)
{
    OpenTradingMenu(Interactor);
}

void ARansumTrader::OpenTradingMenu(AActor* Interactor)
{
    // Check Reputation
    if (MinReputation > 0)
    {
        if (ARansumCharacter* Char = Cast<ARansumCharacter>(Interactor))
        {
            if (ARansumPlayerState* PS = Char->GetPlayerState<ARansumPlayerState>())
            {
                int32 CurrentRep = PS->GetReputation(RequiredFaction);
                if (CurrentRep < MinReputation)
                {
                    UE_LOG(LogTemp, Warning, TEXT("Reputation too low! Requires %d with %d"), MinReputation, (int)RequiredFaction);
                    // TODO: Show UI feedback "Get out!"
                    return;
                }
            }
        }
    }

    if (ARansumPlayerController* PC = Cast<ARansumPlayerController>(Interactor->GetInstigatorController()))
    {
        // PC->Client_OpenShop(this); 
        // TEMPORARY OVERRIDE: Trader logic revision needed if not inheriting Merchant
        PC->Client_OpenShop(nullptr); // Placeholder to pass compile
    }
}

int32 ARansumTrader::GetBuyPrice(URansumItemData* Item)
{
    if (!Item) return 0;
    
    int32 Base = Item->BasePrice;
    float Multiplier = 1.0f;

    // Check Dynamic Market
    // Using Name.ToString() for simple matching against "Weed", "Meth"
    FString ItemName = Item->Name.ToString(); 
    
    if (MarketMultipliers.Contains(ItemName))
    {
        Multiplier = MarketMultipliers[ItemName];
    }
    
    return FMath::RoundToInt(Base * Multiplier);
}

void ARansumTrader::OnMarketPricesReceived(const FMarketPriceData& MarketData)
{
    MarketMultipliers = MarketData.Prices;
    UE_LOG(LogTemp, Log, TEXT("Trader %s updated prices from Dark Web!"), *GetName());
}
