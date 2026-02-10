#include "RansumPlayerController.h"
#include "RansumHUDWidget.h"
#include "Blueprint/UserWidget.h"
#include "RansumCharacter.h"
#include "Components/PanelWidget.h"
#include "InventoryComponent.h"
#include "InventoryComponent.h"
#include "RansumShopWidget.h"
#include "RansumCraftingWidget.h"
#include "RansumMerchant.h"
#include "RansumCraftingBench.h"
#include "RansumLootContainer.h"
#include "RansumDeathWidget.h"
#include "RansumSkillWidget.h"
#include "RansumQuestWidget.h"

ARansumPlayerController::ARansumPlayerController()
{
}

void ARansumPlayerController::BeginPlay()
{
    Super::BeginPlay();
    
    // Create HUD
    if (HUDWidgetClass)
    {
        HUDWidget = CreateWidget<URansumHUDWidget>(this, HUDWidgetClass);
        if (HUDWidget)
        {
            HUDWidget->AddToViewport();
            
            // Initially hide inventory list if desired, or keep open
            if (HUDWidget->InventoryList)
            {
                HUDWidget->InventoryList->SetVisibility(ESlateVisibility::Collapsed);
            }
        }
    }
}

void ARansumPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
}

void ARansumPlayerController::ToggleInventory()
{
    if (!HUDWidget || !HUDWidget->InventoryList) return;

    bIsInventoryOpen = !bIsInventoryOpen;

    if (bIsInventoryOpen)
    {
        HUDWidget->InventoryList->SetVisibility(ESlateVisibility::Visible);
        bShowMouseCursor = true;
        SetInputMode(FInputModeGameAndUI());
        
        // Refresh?
        if (ARansumCharacter* MyChar = Cast<ARansumCharacter>(GetPawn()))
        {
            if (UInventoryComponent* Inv = MyChar->GetInventoryComponent())
            {
                HUDWidget->RefreshInventory(Inv->Items);
            }
        }
    }
    else
    {
        HUDWidget->InventoryList->SetVisibility(ESlateVisibility::Collapsed);
        bShowMouseCursor = false;
        SetInputMode(FInputModeGameOnly());
    }
}


void ARansumPlayerController::ToggleSkills()
{
    // Toggle Skill UI logic here
    UE_LOG(LogTemp, Log, TEXT("Toggle Skills Menu Not Implemented Yet"));
}

void ARansumPlayerController::ToggleQuests()
{
    // Toggle Quest UI logic here
     UE_LOG(LogTemp, Log, TEXT("Toggle Quests Menu Not Implemented Yet"));
}

// --- Shop ---
void ARansumPlayerController::Client_OpenShop_Implementation(ARansumMerchant* Merchant)
{
    if (!ShopWidgetClass) return;

    if (!ShopWidget)
    {
        ShopWidget = CreateWidget<URansumShopWidget>(this, ShopWidgetClass);
    }

    if (ShopWidget)
    {
        // Populate Stock?
        if (Merchant)
        {
            ShopWidget->MerchantStock = Merchant->Stock;
            // ShopWidget->ProcessStock(); // Logic to refresh UI
        }

        ShopWidget->AddToViewport();
        bShowMouseCursor = true;
        SetInputMode(FInputModeUIOnly()); // Or GameAndUI
    }
}

// --- Crafting ---
void ARansumPlayerController::Client_OpenCrafting_Implementation(ARansumCraftingBench* Bench)
{
    if (!CraftingWidgetClass) return;

    if (!CraftingWidget)
    {
        CraftingWidget = CreateWidget<URansumCraftingWidget>(this, CraftingWidgetClass);
    }
    
    if (CraftingWidget)
    {
        CraftingWidget->AddToViewport();
        bShowMouseCursor = true;
        SetInputMode(FInputModeUIOnly());
    }
}

// --- Loot ---
void ARansumPlayerController::Client_OpenLoot_Implementation(ARansumLootContainer* Container)
{
    if (!LootWidgetClass) return;

    if (!LootWidget)
    {
        LootWidget = CreateWidget<UUserWidget>(this, LootWidgetClass);
    }

    if (LootWidget)
    {
         // Pass Container reference to Widget so it knows what to display?
         // Need a generic way or Cast to specific params.
         // For now, assume Widget pulls from a "Context" or we set a variable via BP or Interface.
         // Or simpler: Just showing it, and it finds the interactable via Player's "CurrentInteractable"?
        
        LootWidget->AddToViewport();
        bShowMouseCursor = true;
        SetInputMode(FInputModeUIOnly());
    }
}

void ARansumPlayerController::Client_ShowNotification_Implementation(const FText& Message, FLinearColor Color)
{
    if (HUDWidget)
    {
        HUDWidget->ShowNotification(Message, Color);
    }
}



void ARansumPlayerController::ShowDeathScreen()
{
    if (DeathWidgetClass)
    {
        // Don't create if already exists? Or just create new one.
        URansumDeathWidget* Widget = CreateWidget<URansumDeathWidget>(this, DeathWidgetClass);
        if (Widget)
        {
            Widget->AddToViewport();
            bShowMouseCursor = true;
            SetInputMode(FInputModeUIOnly());
        }
    }
}
