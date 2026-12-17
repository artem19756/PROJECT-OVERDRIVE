# PROJECT: OVERDRIVE

An original open-world 3D action game for Android, built with **Unreal Engine 5.6**.

## Current repository status

This repository now contains the initial Unreal C++ project foundation:
- UE 5.6 project descriptor and C++ game module.
- Android ARM64 / Vulkan-oriented project configuration.
- A custom graphics-settings class with Auto, Low, Medium, High and Ultra presets.
- Runtime controls for FPS cap, render scale, view distance, shadows, textures, effects and anti-aliasing.

**This is an early foundation, not a finished game or installable APK.** Core gameplay classes and mission systems exist in C++, but final city assets, polished vehicle physics, visual HUD/menus and packaged binaries are not ready.

## Open the project

1. Install Unreal Engine **5.6** through the Epic Games Launcher on a Windows or Linux development PC.
2. Install the matching C++ compiler toolchain and Android SDK/NDK components required by that Unreal version.
3. Clone this repository.
4. Right-click `PROJECT-OVERDRIVE.uproject` and generate project files (Windows), then open it in Unreal Editor.
5. Let Unreal compile the C++ module.

## Graphics settings API

The class `UOverdriveGameUserSettings` is registered as the game's user-settings class. It exposes Blueprint-callable functions for:
- Quality presets: Auto / Low / Medium / High / Ultra
- FPS limit: 30–60
- Render scale: 50–100%
- View distance, shadows, textures, effects and anti-aliasing quality

The current Auto preset deliberately starts conservatively for mid-range Android hardware. It is not yet a device benchmark or thermal-adaptation system. The eventual UMG settings screen still needs to be built in the editor.

## Android target

The initial configuration targets ARM64 and Vulkan. Actual device support and performance must be verified on physical phones. High/Ultra settings may not be suitable for every device.

## Original content

The game will use its own setting, characters, locations, story and assets rather than copying GTA or other commercial games.
