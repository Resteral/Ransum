# How to Use Ransum Skill & Quest Systems

The C++ classes `URansumSkillData`, `URansumQuestData`, `URansumSkillComponent`, and `URansumQuestComponent` are compiled and ready. Here is how to use them in the Unreal Editor.

## 1. Create Data Assets (Content)
The systems rely on **Data Assets** to define specific skills (like "Double Jump") or Quests (like "Kill 5 Rats").

1. **Right-Click** in the Content Browser content area.
2. Select **Miscellaneous** > **Data Asset**.
3. In the search box, type:
   - `RansumSkillData` (to make a Skill)
   - `RansumQuestData` (to make a Quest)
4. Select the class and click **Select**.
5. **Name your file** (e.g., `DA_Skill_HealthBoost`, `DA_Quest_Tutorial`).
6. **Open the file** and set the properties (Name, Icon, Modifiers, Objectives, etc.).

## 2. Verify GameMode & PlayerState
The logic lives on the `PlayerState`. You must ensure your GameMode uses the correct PlayerState class.

1. Open your active **GameMode** (either C++ `ARansumGameMode` or your Blueprint `BP_GameMode`).
2. If using a Blueprint GameMode:
    - Go to **Class Defaults**.
    - Find **Player State Class**.
    - Set it to `ARansumPlayerState` (or a Blueprint of it, e.g. `BP_RansumPlayerState`).
    *Tip: Create a Blueprint Child of `ARansumPlayerState` called `BP_RansumPlayerState` to allow easy tweaking of default values like `Money`.*

## 3. Accessing Systems in Blueprints
You can access the systems from anywhere (Character, UI, etc.) by getting the Player State.

**Example: Accepting a Quest via NPC**
1. In your NPC Blueprint or Interaction Event:
2. **Get Player State** (from the player pawn).
3. **Cast to `ARansumPlayerState`**.
4. From the Cast node:
   - **Get Quest Component**.
   - Call function `Accept Quest` (Pass in the `DA_Quest` you created in Step 1).
   - **Get Skill Component**.
   - Call function `Add XP` or `Try Unlock Skill`.

## 4. Automatic Features
- **Quest Tracking**: Picking up items automatically updates "Collect" quests because `ARansumCharacter` links the Inventory to the Quest Component.
- **Kill Tracking**: Killing an enemy (handled in `ARansumGameMode`) automatically updates "Kill" quests.
- **Saving/Loading**: The GameMode automatically saves/loads Skills, Quests, Money, and Inventory when the game starts or stops.
