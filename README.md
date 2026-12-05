# Knightfall

A Soulslike action game prototype built with **Unreal Engine 5.8** and **C++**, made as a learning project while following the Udemy course [Unreal Engine 5: Nhập Môn C++](https://www.udemy.com/course/unreal-engine-5-code/) by **Brandon Vox**.

The course takes you from programming fundamentals (C, C++) to C++ gameplay programming in UE5, with a focus on clean code and the S.O.L.I.D principles.

## Tech stack

- Unreal Engine 5.8
- C++ (gameplay code), Blueprint (glue / data)
- Enhanced Input
- Visual Studio (Windows)

## Repository layout

```
Knightfall/
├── Config/                 # Project settings (.ini)
├── Source/
│   ├── Knightfall.Target.cs
│   ├── KnightfallEditor.Target.cs
│   └── Knightfall/
│       ├── Public/         # Headers
│       │   ├── AnimInstance/   BaseAnimInstance
│       │   ├── AnimNotify/     EndAttack_AN
│       │   ├── Character/      BaseCharacter
│       │   ├── Component/      AttackComponent
│       │   ├── DataAsset/      BaseCharacterData, EnhancedInputData
│       │   └── Interface/      AttackInterface
│       └── Private/        # Implementations (same structure as Public)
├── Knightfall.uproject
└── .vsconfig
```

> **Note:** The `Content/` folder (assets: meshes, animations, maps, Blueprints...) is **not** stored in this repository. Assets are versioned separately with Perforce. Cloning this repo alone lets you build the C++ code, but the editor will be missing maps and assets.

## Getting started

1. Install **Unreal Engine 5.8** and **Visual Studio** with the workloads listed in `.vsconfig` (Visual Studio Installer will prompt you when you open the solution).
2. Clone the repository:
   ```bash
   git clone https://github.com/ductrungg01/Knightfall.git
   ```
3. Get the `Content/` folder from Perforce and place it in the project root.
4. Right-click `Knightfall.uproject` → **Generate Visual Studio project files**.
5. Open `Knightfall.sln`, set the configuration to **Development Editor / Win64**, and build.
6. Open `Knightfall.uproject` to launch the editor.

## Progress

Following the course sections (last updated: 2026-12-05):

- [x] Introduction
- [x] C programming
- [x] C++ programming
- [x] Unreal Engine setup
- [x] Character movement
- [ ] Attacking *(in progress)*
- [ ] Sound & effects
- [ ] Terra character
- [ ] Widgets (health & stamina bars)
- [ ] Basic AI
- [ ] Stamina
- [ ] Advanced AI (Behavior Tree)

## Credits

- Course: [Unreal Engine 5: Nhập Môn C++](https://www.udemy.com/course/unreal-engine-5-code/) by Brandon Vox
- This repository contains only my own code written while following the course. Course videos and assets are not included.
