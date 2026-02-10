# How to Test the Drug/Farming System

There are two ways to test the drug system: using the built-in **Automation Test** (fast, verifies logic) or **Manual In-Game Testing** (verifies visuals and gameplay).

## 1. Automated Testing (Fastest)
I found an existing automation test in `RansumPlantingTest.cpp`. This test automatically spawns a character, gives them a seed, plants it, forces it to grow, and harvests it to ensure the inventory logic works.

**To run it:**
1. Open Unreal Editor.
2. Go to **Tools** > **Session Frontend**.
3. Click the **Automation** tab.
4. In the `Engine` > `Ransum` > `Gameplay` category, check **Planting**.
5. Click **Start Tests**.
   - *Result:* You should see a generic "Pass" if the logic (Planting -> Growing -> Harvesting) is working code-wise.

## 2. Manual Testing (In-Game)
Since the `ARansumCharacter` currently has prototype variables for planting, here is how to set it up in the Editor.

### Step A: Create the Items
1. Create a Seed Item (Data Asset -> `RansumItemData`):
   - Name: `DA_Seed_Weed`
   - Name: "Weed Seed"
   - Usage Type: `Consumption` (or Construction if you change logic later)
2. Create a Product Item (Data Asset -> `RansumItemData`):
   - Name: `DA_Product_Weed`
   - Name: "Bag of Weed"
   - Base Price: 100

### Step B: Setup the Plant
1. Create a Blueprint Class based on `RansumPlant`.
   - Name: `BP_WeedPlant`
2. Open it and set the settings:
   - **Harvest Item**: `DA_Product_Weed`
   - **Growth Time**: 5.0 (for fast testing)
   - *Optional:* Add static meshes to the `MeshComp` for visuals.

### Step C: Configure the Character
1. Open `BP_RansumCharacter`.
2. Look for the Category **"Ransum | Farming"** (defined in C++).
3. Set the variables:
   - **Plant Class**: `BP_WeedPlant`
   - **Seed Item Data**: `DA_Seed_Weed`

### Step D: Bind the Keys
1. Open `BP_RansumCharacter` or your Input Mapping Context.
2. Ensure you have an Input Action for **Interact** (usually 'E').
3. Create a temporary debug key (e.g., 'P') to call the logic:
   - Event P -> Call Function `Server Try Plant Seed`.

### Step E: Play
1. Play in Editor.
2. Give yourself a seed (or ensure you start with one).
   - *Debug:* Add `DA_Seed_Weed` to the "Default Items" or manually add code to give it on BeginPlay.
3. Aim at the ground and press 'P'.
4. Watch the plant appear.
5. Wait 15 seconds (Seed -> Veg -> Flower -> Harvest).
6. When it says "Harvest", press 'E'.
7. Check your inventory to see if you have the "Bag of Weed".
