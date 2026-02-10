# How to Setup 1st & 3rd Person Perspectives

The `ARansumCharacter` C++ class already includes two cameras:
1.  **FollowCamera** (3rd Person, attached to a CameraBoom).
2.  **FirstPersonCamera** (1st Person, attached to the Head area).

However, you need to configure the **Meshes** and the **Toggle Logic** in your Blueprint.

## 1. Mesh Setup (The Visuals)
You have two main strategies. Choose one:

### Option A: "True First Person" (Single Mesh)
You use one full-body mesh and place the camera on the head.
1.  Open `BP_RansumCharacter`.
2.  Select the **FirstPersonCamera** in the Components panel.
3.  In Details, verify it is attached to the **Mesh** (Parent Socket: `head` or `Head`).
4.  **Problem**: You might see the inside of your own face.
5.  **Fix**: High-quality modular meshes meant for True FP, or hiding the head bone (advanced).

### Option B: Separate Arms (Twin Meshes) - **Recommended**
You use a Full Body for 3rd Person (and Shadows), and a specialized "Arms Only" mesh for 1st Person.

1.  Open `BP_RansumCharacter`.
2.  **Add Component** -> **Skeletal Mesh**. Name it `Mesh_Arms`.
3.  Parent it to the **FirstPersonCamera**.
4.  Set the `Mesh_Arms` to **Only Owner See** (Search "Owner" in details).
5.  Set the main `Mesh` (Body) to **Owner No See** (Search "Owner").
    - *Note:* If you set Body to Owner No See, you won't see your legs in 1st person. If you want legs, use Option A or advanced hiding.

## 2. Toggling Perspectives (The Logic)
The C++ code doesn't force a perspective, so you can switch them freely in Blueprint.

1.  **Create an Input Action** (e.g., `IA_SwitchCamera`) and map it to a key (e.g., 'V').
2.  In `BP_RansumCharacter` Event Graph:
3.  Add the **IA_SwitchCamera** event.
4.  Drag in **FirstPersonCamera** and **FollowCamera**.
5.  Use a **FlipFlop** node.
    - **A (Go to 1st Person)**:
        - `FirstPersonCamera` -> **Set Active (True)**.
        - `FollowCamera` -> **Set Active (False)**.
        - `bUseControllerRotationYaw` -> **True** (Character turns with mouse).
    - **B (Go to 3rd Person)**:
        - `FirstPersonCamera` -> **Set Active (False)**.
        - `FollowCamera` -> **Set Active (True)**.
        - `bUseControllerRotationYaw` -> **False** (Character can run towards camera, if Desired).

## 3. Adjusting Camera Positions
- **TP**: Click `CameraBoom` component. Adjust **Target Arm Length** (e.g. 400) and **Socket Offset** (e.g. Z: 50, Y: 50 for over-the-shoulder).
- **FP**: Click `FirstPersonCamera`. Adjust location to be at eye level (Z: ~160-170 relative to capsule, or 0 relative to Head socket).
