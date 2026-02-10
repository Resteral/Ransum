# How to Test the Character System

The `ARansumCharacter` implements core gameplay mechanics including Movement, Interaction, Health/Combat, and Carrying.

## 1. Verify Input Mappings
Ensure your **Enhanced Input** configuration (Input Mapping Context) has the following Actions bound:
- **Jump**: Spacebar (Standard)
- **Move**: WASD (Vector2D)
- **Look**: Mouse XY (Vector2D)
- **Interact**: E
- **Fire**: Left Mouse Button (LMB)
- **Inventory**: I or Tab
- **Skill Menu**: K
- **Quest Menu**: J or L

## 2. Test Features

### A. Movement & Look
1. **Play in Editor**.
2. Verify WSAD moves the character relative to the camera look direction.
3. Verify Mouse movement rotates the Camera (Control Rotation).
4. Verify Spacebar makes the character Jump (Standard CharacterMovement).

### B. Interaction
1. Place an actor in the world that implements `UInteractableInterface` (or checking for one).
   *Tip: The `ARansumPlant` implements this.*
2. Walk within 300 units (Interaction Distance).
3. Press **'E'**.
4. Verify `OnInteract` is called (use Breakpoint in `ARansumCharacter.cpp` or check Log).

### C. Combat (Firing)
1. Press **LMB (Left Mouse Button)**.
2. Verify `StartRedLight` is called.
   - It sets a timer calling `FireShot` every 0.5s.
   - It performs a Line Trace from the camera center.
3. **Validation**: Check Output Log for "FireShot" or place a Breakpoint.

### D. Carrying Objects
1. To test picking up objects, you need an Actor with `Simulate Physics` enabled.
2. In your Level Blueprint or via a helper Key (add debug key 'C'), call `PickupObject` passing the actor you are looking at.
   - *Logic:* It disables physics on the object and attaches it to the "CarrySocket" (or Root if missing).
3. To Drop, call `DropObject` (debug key 'V').
   - *Logic:* Detaches object and re-enables physics.

### E. Health & Damage
1. Use the console command `DamageTarget [Available if you add a CheatManager]` or call `TakeDamage` on yourself via Blueprint.
2. Verify:
   - Health decreases (Log: "Player X took Y damage").
   - `OnHealthUpdated` event is fired (update UI).
   - If Health <= 0, Ragdoll physics are enabled (`SetSimulatePhysics(true)`).
