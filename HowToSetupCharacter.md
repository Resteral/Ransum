# How to Set Up Your Playable Character

To use the new C++ features (Inventory, Drugs, Skills) on your character, your Blueprint must inherit from the C++ class `ARansumCharacter`.

## Option A: Reparent an Existing Character (Recommended)
If you already have a character Blueprint (like `BP_ThirdPersonCharacter`) with meshes and animations set up, do this:

1.  **Open your Character Blueprint** (e.g., `BP_ThirdPersonCharacter`).
2.  Click **File** in the top-left menu bar of the Blueprint Editor.
3.  Select **Reparent Blueprint**.
4.  Search for and select **`RansumCharacter`**.
5.  **Compile** the Blueprint.

### ⚠️ Important: Check Components
The `ARansumCharacter` C++ class comes with its own Camera and SpringArm.
- If your Blueprint **already had** a Camera/SpringArm, you might now have **duplicates** (e.g., `CameraBoom` and `CameraBoom_1`).
- **Fix**: Delete the ones you added in the Blueprint and use the "Inherited" ones, OR ensure the C++ ones are set up how you like in the Details panel.

## Option B: Create a New Character
If you want to start fresh:

1.  In the **Content Browser**, Right-Click.
2.  Select **Blueprint Class**.
3.  Expand "All Classes" and search for **`RansumCharacter`**.
4.  Select it and name it (e.g., `BP_RansumPlayer`).
5.  Open it and assign your **Mesh** (Skeletal Mesh) and **Anim Class**.

## Verify GameMode
Finally, tell the game to spawn YOU as this character.

1.  Open your **GameMode** definition (e.g., `BP_ThirdPersonGameMode`).
2.  Locate **Default Pawn Class**.
3.  Set it to your Blueprint (e.g., `BP_ThirdPersonCharacter` or `BP_RansumPlayer`).
4.  **Play** the game.
    - *Test*: Press 'I' (Inventory) or 'K' (Skills). If menus open (or logs appear), it worked!
