# Pokopia eVRlution

**Pokopia eVRlution** is a PCVR and mixed reality mod for Pokémon Pokopia that runs through [Recompia](https://github.com/segadreamcat/Recompia). You can explore in first or third person, use your hands to switch moves and interact with Pokémon, or play on a virtual tabletop in your room.

[Watch the update video](https://www.youtube.com/watch?v=c8oCcbX0iI8) · [Installation and controls](READ%20FIRST.md) · [Build from source](SOURCE.md)

## Compatibility

I run the **base game** on my Windows x64 PC through **Recompia 0.16.0**, using a **Meta Quest 3** with **Virtual Desktop**.

**Compatibility with other headsets, DLC and DLC updates is unconfirmed.** The installer checks for extracted game data ID `655360`.

You’ll need your own working copy of the game and an OpenXR setup. For Tabletop MR on Quest 3, use VDXR in Virtual Desktop for passthrough and hand tracking.

## Getting started

1. Run the game through Recompia in desktop mode. Confirm your save works, close the game and back up your save.
2. Download **eVRlution-0.1.0-Full-Windows-x64.zip** from GitHub Releases and extract the full ZIP.
3. Run **Setup.exe**, type **I**, press Enter and select **pkp.exe** in your Recompia game folder.
4. Open **Play eVRlution.bat** for VR or mixed reality. Open **Play-Flat.bat** for desktop play. Both use the same save in this game folder.
5. In VR, click the right stick on the title screen or both sticks together during play to open **VR Options**. Under **Play Style**, choose Evolved Mode, Normal First, Normal Third or [Tabletop MR](READ%20FIRST.md#mixed-reality).

## Play styles

| Mode | How it plays |
| --- | --- |
| Evolved Mode | Use motion controls, physical tools and card decks in first person. |
| Normal First | See through your character’s eyes and use regular controller buttons. |
| Normal Third | Keep the third-person camera and use a controller, including an Xbox gamepad. |
| Tabletop MR | Position and resize the board, then lift characters into your room. |

## Features

- **Move and inventory cards.** Click the left stick for moves or the right stick for items. Swipe through categories, check quantities and pin favorites.
- **Motion controls.** Use vines, blades, boxing gloves, digging paws and Strength arms. Your fingers respond to the controller buttons and your hands match your character’s skin tone.
- **Exploration and building.** Pick fruit, plant seeds, feed Pokémon and place blocks with a grid preview. Optional microphone controls support inhaling, placing blocks and using Water Gun.
- **Handheld devices.** Reach for your backpack, check the map on the flip-up Pokédex or use the camera for in-game photos and selfies.
- **Mixed reality.** Bring up to four characters into your room, including your player. Set up furniture, build on the floor or switch to a virtual TV or arcade screen.
- **Comfort and performance.** Adjust camera height, turning, haptics and image sharpness. Fixed foveation depends on hardware support. Experimental GPU frame generation starts on with Play eVRlution. You can switch it off in VR Options → Performance.

The Full download includes the same move cards, card backs, hand models, food, backpack and Pokédex shown in my setup. The installer builds inventory pictures and small character portraits from your own game files. No separate art pack is needed. Moves unlock through normal gameplay.

## Downloads and credits

The separate **eVRlution-0.1.0-Full-Source.zip** attached to the release contains the runtime and installer source. The game executable, keys and saves are excluded from the downloads.

This is an unofficial fan mod. [Artwork credits](ARTWORK.md) · [Software credits](CREDITS.md)
