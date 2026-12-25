# Splinter Cell: Conviction – H2H Real Restoration

**A restoration of the hidden H2H Real feature from the May 29, 2009 E3 prototype of Tom Clancy's Splinter Cell: Conviction.**

This ASI plugin re-enables the game's hidden `H2H Real` functionality, restoring the cinematic camera behavior and accompanying slow-motion sound effects during hand-to-hand takedowns.

Press **F8** to toggle the feature on or off while playing.

## Comparison

The following comparison shows the original game behavior alongside the restored H2H Real functionality.

| With H2H Real (Enabled) | Without H2H Real (Disabled) |
|:---:|:---:|
| Original behavior | Restored behavior |

![H2H Real Comparison](media/h2h-real-comparison.gif)

## Features

- Restores the hidden **H2H Real** functionality.
- Re-enables the cinematic camera behavior during hand-to-hand takedowns.
- Restores the accompanying slow-motion audio effects.
- Toggle the feature at any time using **F8**.
- No configuration files required.

## Installation

### Requirements

- A PC copy of Tom Clancy's Splinter Cell: Conviction.
- An ASI Loader.
- A compatible `version.dll` loader, such as the one distributed with [ThirteenAG's WidescreenFixesPack / Fusion Fix](https://github.com/ThirteenAG/WidescreenFixesPack/releases?q=splinter+cell+conviction&expanded=true).

### Installing

1. Download the latest release from the **Releases** section.
2. Extract `h2h_real.asi` into:

   `Splinter Cell Conviction/src/system/scripts/`

3. Make sure an ASI Loader is installed and working. If you're already using Fusion Fix, its included loader can be used.
4. Launch the game.

### Controls

| Key | Function |
|---|---|
| F8 | Enable / Disable H2H Real |

The feature is enabled by default when the plugin loads.

## Background & Discovery

The H2H Real functionality originally appeared in an early development build of Splinter Cell: Conviction, specifically the **May 29, 2009 E3 prototype**.

The prototype featured a cinematic camera during hand-to-hand takedowns, accompanied by slow-motion sound effects.

In August 2026, while investigating the Windows version of the game using Cheat Engine, I came across the internal variable:

`m_bEnableH2HReal`

Its presence suggested that the functionality might not have been completely removed from the retail version of the game.

This discovery led me to investigate whether it was possible to reactivate the feature.

On **December 25, 2026**, I consulted Claude AI (Anthropic) to investigate how the hidden functionality could be restored.

With Claude's assistance, I managed to develop an ASI plugin that hooks into the game's camera-related functionality and keeps the H2H Real flag enabled. The implementation also allows the player to toggle the feature using F8.

The result is an attempt to bring back a piece of Conviction's early development history, making the H2H Real functionality accessible in the retail PC game.

## Technical Information

The plugin works by:

- Locating the game's camera-related function through signature scanning.
- Hooking the function using MinHook.
- Identifying the player's pawn.
- Modifying the flag associated with `m_bEnableH2HReal` at offset `+0xA28`.
- Using bit `2` to enable or disable the functionality.
- Detecting F8 presses to toggle the feature.

The plugin also generates a `.log` file alongside the ASI module for basic debugging information.

## Credits & Acknowledgements

**Original discovery, research, testing and project direction:**

[Splinter Cell Video Game Series](https://www.youtube.com/@SplinterCellVideoGameSeries) – Original discoverer and project creator.

**AI-assisted reverse engineering and development:**

Claude AI (Anthropic) – Assistance with investigating, understanding and implementing the restoration of H2H Real.

**ASI Loader and camera-hooking reference:**

[ThirteenAG](https://github.com/ThirteenAG) – WidescreenFixesPack / Fusion Fix. Credit for the `version.dll` loader used with this project and the camera-hooking approach that served as a reference.

**Documentation and README:**

ChatGPT (OpenAI) – Assistance with project documentation and GitHub README preparation.

Special thanks to the Splinter Cell modding community for keeping these games alive and making restorations like this possible.

## Disclaimer

This is an unofficial fan-made modification. It is not affiliated with, endorsed by, or supported by Ubisoft.

Tom Clancy's Splinter Cell and all associated trademarks and assets belong to their respective owners.

This project does not include or distribute any original Ubisoft game assets.
