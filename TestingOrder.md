# Recommended Testing Order

Since many systems utilize the **Inventory** or **Character** as a base, you should test in this specific order to minimize confusion.

## 1. Character Core (Movement & Input)
**File:** [HowToTestCharacter.md](HowToTestCharacter.md)
*Why:* If you cannot interact ('E') or move, you cannot test anything else.
*   **Verify**: WSAD, Look, Jump, and **Interact Key Binding**.

## 2. Inventory System
**File:** [HowToTestInventorySystem.md](HowToTestInventorySystem.md)
*Why:* Drugs, Weapons, and Construction all require items in your inventory.
*   **Verify**:
    *   Adding Items (via Debug Key 'O' or Pickup).
    *   Stacking Logic (Items stack up to MaxStack).
    *   UI Display (Press 'I').

## 3. Drug Farming (The Economy)
**File:** [HowToTestDrugSystem.md](HowToTestDrugSystem.md)
*Why:* Uses both Interaction (Planting/Harvesting) and Inventory (Seeds/Product).
*   **Verify**:
    *   Farming Loop: Seed -> Plant -> Grow -> Harvest -> Product.

## 4. Skills & Quests (Meta-Game)
**File:** [HowToUseNewSystems.md](HowToUseNewSystems.md)
*Why:* Quests track *events* from the previous systems (e.g. "Harvest 5 Weed" or "Kill 1 Enemy").
*   **Verify**:
    *   Accepting a Quest (Data Asset).
    *   Performing the action (e.g. Harvest).
    *   Checking completion.
