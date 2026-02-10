#include "RansumAPISubsystem.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
#include "Serialization/JsonSerializer.h"
#include "JsonObjectConverter.h"

void URansumAPISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    UE_LOG(LogTemp, Log, TEXT("Ransum API Subsystem Initialized."));
}

void URansumAPISubsystem::FetchMarketPrices()
{
    FHttpRequestRef Request = FHttpModule::Get().CreateRequest();
    
    // In a real scenario, this would be your API endpoint (e.g., localhost:3000/api/market)
    // For now, we can use a mock endpoint or just sim it.
    // Let's use a dummy JSON placeholder just to prove HTTP works, 
    // OR just use a non-existent one and mock the response in the handler for now if we don't have a server running.
    
    // Let's use a public test API just to get a 200 OK, logic will parse dummy data.
    Request->SetURL("https://jsonplaceholder.typicode.com/todos/1"); 
    Request->SetVerb("GET");
    Request->OnProcessRequestComplete().BindUObject(this, &URansumAPISubsystem::OnFetchMarketPricesResponse);
    Request->ProcessRequest();
    
    UE_LOG(LogTemp, Log, TEXT("Requesting Market Prices..."));
}

void URansumAPISubsystem::OnFetchMarketPricesResponse(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    if (bWasSuccessful && Response.IsValid())
    {
        UE_LOG(LogTemp, Log, TEXT("Market Data Received: %s"), *Response->GetContentAsString());

        // Parse JSON (Mocking the data since we hit a generic API)
        FMarketPriceData Data;
        Data.Prices.Add("Weed", 1.5f); // 50% Markup
        Data.Prices.Add("Meth", 0.8f); // 20% Discount
        
        // Broadcast
        OnMarketPricesReceived.Broadcast(Data);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to Fetch Market Prices"));
    }
}
