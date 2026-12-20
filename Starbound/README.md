# Bound with the Stars — Stage 1

This directory contains an Unreal Engine 5.3 C++ project for **Bound with the Stars**. It is an isolated Stage 1 foundation and does not modify the existing HTML games in the repository root.

## Included

- Third-person character movement with WASD or arrow keys.
- Mouse-controlled spring-arm camera.
- Jumping and character rotation toward movement.
- A player controller with game-only input mode.
- A game mode that selects the character and player controller.
- A procedural Stage 1 environment with a floor, crates, boundary walls, and a directional light.
- Placeholder character visuals using Unreal Engine basic shapes.

## Open and run

1. Open `Starbound.uproject` with Unreal Engine 5.3 or a compatible UE5 version.
2. Allow Unreal to generate project files and compile the C++ module.
3. Create an empty level and save it as `/Game/Maps/LMA_Stage1`.
4. In **Project Settings → Maps & Modes**, set **Game Default Map** to `/Game/Maps/LMA_Stage1`.
5. Set **Default GameMode** to `/Script/Starbound.StarboundGameMode`. The project configuration also declares this as the global default game mode.
6. Press **Play**.

The game mode spawns `StarboundWorld` at runtime, so the Stage 1 geometry does not require placed level actors. The character is moved above the floor on its first play frame when it spawns at the world origin.

## Controls

| Input | Action |
|---|---|
| W / S or Up / Down | Move forward and backward |
| A / D or Left / Right | Strafe left and right |
| Mouse | Look around |
| Space | Jump |

## Validation status

The sandbox does not contain Unreal Engine or UnrealBuildTool, so the C++ module has not been compiled here. The project must be compiled and smoke-tested in Unreal Engine before the Stage 1 milestone is considered complete.

## Next milestone

Stage 2 replaces the placeholder geometry with original Blender-created assets and builds the first explorable area of Vareth Prime. The galaxy, quest, NPC, economy, and spaceflight systems remain later milestones.
