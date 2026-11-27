# OpenWorld Action Prototype

An original third-person open-world action game prototype built with Unreal Engine 5.

## Features

- Camera-relative third-person movement with smooth character turning
- Tunable acceleration, braking, and ground friction
- Hold Left Shift to sprint; press Left Control to toggle crouch; Space to jump
- Camera spring-arm lag for smoother following
- Nanite, Lumen, and virtual shadow map project settings

## Requirements

- Unreal Engine 5.5
- Visual Studio 2022 or a compatible IDE

## Getting started

1. Clone the repository.
2. Open `OpenWorldAction.uproject` in Unreal Engine.
3. Generate project files and build the `OpenWorldAction` target.
4. Open a level and add a Player Start to test the default game mode.

## Human character appearance and animation

The C++ character class provides movement and camera behavior, but it does not include a human mesh or animation assets. For a realistic anatomical body and natural locomotion, add a properly licensed, rigged human character (for example, a MetaHuman or a suitable Unreal mannequin/marketplace character) and assign its skeletal mesh and Animation Blueprint in a Blueprint subclass of `AProtoThirdPersonCharacter`. Use a retargeted locomotion set with start/stop, turns, walk, run, sprint, jump, and crouch animations; tune the Animation Blueprint's blend spaces and foot placement for the chosen rig. Visual realism depends on the selected character assets, materials, lighting, and animation—not C++ movement values alone.
