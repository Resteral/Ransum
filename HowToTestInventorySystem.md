# How to Test the Inventory System

There are two primary ways to test the Inventory system: using the built-in **Automation Test** (verifies backend logic like stacking) or **Manual In-Game Testing** (verifies UI and interaction).

## 1. Automated Testing (Backend Logic)
The codebase includes an automation test `RansumInventoryTest.cpp` that verifies:
- Adding items
- Stacking logic (e.g. max stack 5)
- Removing items correctly across stacks

**To run it:**
1. Open Unreal Editor.
2. Go to **Tools** > **Session Frontend**.
3. Click the **Automation** tab.
4. In the `Engine` > `Ransum` > `Inventory` category, check **StackingLogic**.
5. Click **Start Tests**.
   - *Result:* The test passes if items stack correctly up to their MaxStack limits.

## 2. Manual Testing (In-Game & UI)
To test the inventory visually, you need to add items to your character and open the inventory screen.

### Step A: Setup Test Items (If not already created)
1. Create a Test Item (Data Asset -> `RansumItemData`):
   - Name: `DA_Apple`
   - Max Stack: 10
   - Icon: (Assign a texture, e.g., a green square)

### Step B: Add Items to Character
**Option 1: Debug Keys**
If you haven't implemented picking up ground items yet, add a temporary debug key in `BP_RansumCharacter`:
1. Open `BP_RansumCharacter`.
2. Add key event **'O'** (for Give Object).
3. **Get Inventory Component** -> Call `Add Item`.
4. Select `DA_Apple` and Quantity `5`.

**Option 2: Pickup Logic**
If you have `ARansumPickup` actors in the world:
1. Drag the `DA_Apple` into the "Item Data" property of a Pickup actor in the level.
2. Play the game and walk over/interact with it.

### Step C: Verify UI
1. Play in Editor.
2. Press **'O'** (or pickup item) to add items.
3. Press **'I'** (or Tab) to open the Inventory Menu.
   - *Note:* Ensure your Player Controller (`BP_RansumPlayerController`) is set to create/show the Inventory Widget on press.
4. Verify you see the "Apple" icon and the quantity "5".
5. Press 'O' again. Verify quantity updates to "10".
6. Press 'O' again. Verify a **new stack** (slot 2) is created with "5" (since Max Stack is 10).
