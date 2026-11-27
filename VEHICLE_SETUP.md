# Vehicular prototype

A basic `AWheeledVehiclePawn` implementation is included as `AProtoVehicle`.

Before running a vehicle, create a Blueprint subclass of `ProtoVehicle`, assign a licensed wheel-ready mesh and wheel class, set wheel radius and suspension values, configure at least four wheel components, and add a collision-preserving physics asset. The code provides throttle, steering, handbrake, and chase-camera controls.

## Controls

- W / S: throttle and reverse
- A / D: steering
- Space: handbrake
- Left Shift: character sprint
- Left Control: character crouch

## Test map setup

1. Open Unreal Engine and create an empty `ThirdPersonMap` level.
2. Enable Nanite and Lumen where supported.
3. Add a World Partition-compatible landscape or simple ground plane.
4. Place a Player Start and the `ProtoVehicle` Blueprint.
5. Set `ThirdPersonMap` as the Project/Editor default map.

Binary `.umap` assets cannot be authored through source text. They must be created and saved inside Unreal Editor.
