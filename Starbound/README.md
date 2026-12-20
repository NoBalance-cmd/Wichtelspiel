# Starbound Outlaw — Vareth Prime Vertical Slice

This directory contains an Unreal Engine 5.3 C++ project for **Starbound Outlaw**. It is an isolated playable vertical slice and does not modify the existing HTML games in the repository root.

## Art direction

The uploaded reference images guide the look: a rugged armored character silhouette, dense sci-fi outpost architecture, cinematic sunlight, cyan/orange accent lighting, and the **STARBOUND OUTLAW** title treatment. The current geometry is procedural placeholder geometry using Unreal Engine basic shapes; it is not a replacement for original Blender-created PBR assets.

## Included

- Third-person character movement with WASD or arrow keys.
- Mouse-controlled spring-arm camera and jumping.
- An armored character silhouette with helmet, backpack, shoulder plates, and blaster.
- A procedural Vareth Prime outpost with a landing pad, crates, tower, habitat, pipes, boundary walls, signage, and accent lighting.
- Quartermaster Vey NPC interaction and a bounty quest.
- Blaster projectiles, a bounty target with health, and a 2,500-credit reward.
- A flyable spaceship with mouse steering, forward/strafe movement, and vertical movement.
- On-screen quest and reward messages.

## Playable loop

1. Open the project and press **Play**.
2. Move near **Quartermaster Vey** and press **F** to accept the bounty.
3. A raider spawns at the eastern ridge. Aim with the mouse and press **Left Mouse Button** to fire until the raider is destroyed.
4. Return to Vey if desired; the game mode awards **2,500 Cr** when the target is destroyed.
5. Move near the ship and press **F** to possess it. Press **F** again to exit.

## Open and run

1. Open `Starbound.uproject` with Unreal Engine 5.3 or a compatible UE5 version.
2. Allow Unreal to generate project files and compile the C++ module.
3. Create an empty level and save it as `/Game/Maps/LMA_Stage1`.
4. In **Project Settings → Maps & Modes**, set **Game Default Map** to `/Game/Maps/LMA_Stage1`.
5. Set **Default GameMode** to `/Script/Starbound.StarboundGameMode`. The project configuration also declares this as the global default game mode.
6. Press **Play**.

The game mode spawns the outpost, NPC, and ship at runtime. The bounty target is spawned when the quest is accepted.

## Controls

| Input | On foot | In ship |
|---|---|---|
| W / S or Up / Down | Move forward and backward | Forward and backward |
| A / D or Left / Right | Strafe left and right | Strafe left and right |
| Mouse | Look around | Steer |
| Space | Jump | — |
| Left Mouse Button | Fire blaster | — |
| F | Talk to NPC or enter ship | Exit ship |
| Q / E | — | Ascend / descend |

## Validation status

The sandbox does not contain Unreal Engine or UnrealBuildTool, so the C++ module has not been compiled here. The project must be compiled and smoke-tested in Unreal Engine before this vertical slice is considered playable.

## Next milestone

Expand the slice with original Blender-created PBR assets, additional Vareth Prime locations, more quests and NPC routines, inventory/economy systems, save/load, and additional planets. The full 20-planet galaxy, main story, and 40 side quests remain later milestones.
