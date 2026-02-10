#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RansumPlayerController.generated.h"

class URansumHUDWidget;

/**
 * Ransum Player Controller - Manages UI and Input Mode
 */
UCLASS()
class RANSUM_API ARansumPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
    ARansumPlayerController();
    
    // UI Classes
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<URansumHUDWidget> HUDWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    URansumHUDWidget* HUDWidget;

    // Logic
    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleInventory();

    // --- Shop UI ---
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<class URansumShopWidget> ShopWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class URansumShopWidget* ShopWidget;

    UFUNCTION(Client, Reliable)
    void Client_OpenShop(class ARansumMerchant* Merchant);
    // ----------------

    // --- Crafting UI ---
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<class URansumCraftingWidget> CraftingWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class URansumCraftingWidget* CraftingWidget;

    UFUNCTION(Client, Reliable)
    void Client_OpenCrafting(class ARansumCraftingBench* Bench);
    // -------------------

    // --- Loot UI ---
    // Reuse HUD Inventory List or dedicated widget? 
    // Let's use a dedicated "Container" widget that shows Player Inv AND Container Inv.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<class UUserWidget> LootWidgetClass; // WBP_LootContainer

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    class UUserWidget* LootWidget;

    UFUNCTION(Client, Reliable)
    void Client_OpenLoot(class ARansumLootContainer* Container);
    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleQuests();

    UFUNCTION(Client, Reliable)
    void Client_ShowNotification(const FText& Message, FLinearColor Color);
    // ---------------

    UFUNCTION(BlueprintPure, Category = "UI")
    URansumHUDWidget* GetHUDWidget() const { return HUDWidget; }

    // Death UI
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<class URansumDeathWidget> DeathWidgetClass;

    UFUNCTION(BlueprintCallable, Category = "UI")
    void ShowDeathScreen();

    // --- Inputs ---
    UFUNCTION(BlueprintCallable, Category = "UI")
    void ToggleSkills();

    // ---------

protected:
    virtual void BeginPlay() override;
    virtual void OnPossess(APawn* InPawn) override;

    bool bIsInventoryOpen = false;
};
