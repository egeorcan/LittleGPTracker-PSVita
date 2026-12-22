<div align="center">

<img src="docs/images/piggy-vita.png" width="560" alt="Piggy on the screen of a PS Vita">

# Little Piggy Tracker for PS Vita

**Make music on your PS Vita.**

[![Vita build](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml/badge.svg?branch=master)](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml)

[Installation](#installation) · [Controls](#controls) · [Manual](docs/wiki/What-is-LittlePiggyTracker.md)

</div>

This is an unofficial PS Vita port of [Little Piggy Tracker](https://github.com/djdiskmachine/LittleGPTracker) (LittleGPTracker, "the Piggy"), a sample-based music tracker for handheld consoles. It works like [Little Sound DJ](https://www.littlesounddj.com/lsd/index.php) and came before the [M8 tracker](https://www.dirtywave.com).

Based on version **1.6.0-bacon20**.

> **Status: early test version.** It builds with VitaSDK, and loading, playing, saving and rendering were tested in a PC build with simulated Vita buttons. It still needs testing on real consoles. Back up your songs.

![The Song screen playing a demo song](docs/images/song-screen.png)

*The Song screen, from the PC test build at the Vita's resolution.*

## Installation

You need a Vita that can run homebrew, with [VitaShell](https://github.com/TheOfficialFloW/VitaShell).

1. Open the [newest Vita build](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml?query=is%3Asuccess): sign in to GitHub, click the top entry, scroll down to **Artifacts** and click **littlegptracker-vita**. Unzip it.
2. For sounds and demo songs, download and unzip [lgpt-resources](https://github.com/djdiskmachine/lgpt-resources/archive/refs/heads/main.zip).
3. Copy the files to your Vita:

   | File | Where it goes |
   |---|---|
   | `littlegptracker-vita.vpk` | `ux0:/` |
   | everything in the `lgpt` folder | `ux0:/data/lgpt/` |
   | `samplelib` and the `lgpt_...` song folders | `ux0:/data/lgpt/` |

4. In VitaShell, open `littlegptracker-vita.vpk` to install it.
5. Start **Piggy Tracker** from the home screen.

## Controls

| Vita button | What it does |
|---|---|
| D-pad | Move the cursor |
| Cross | A: enter, select |
| Circle | B |
| Cross + D-pad | Change a value |
| R + D-pad | Move between screens |
| START | Play / stop |
| L | Extra functions, see the manual |

To swap A and B, add `<INVERT value="YES"/>` on a new line under `<CONFIG>` in `config.xml`, and delete `mapping.xml`.

The map in the corner of the screen shows where you are: **S**ong, **C**hain, **P**hrase, **I**nstrument, with **P**roject above and tables below.

To save, stop playback, press **R + Up** on the Song screen and choose **Save Song**.

## What works

| Feature | Vita |
|---|---|
| Samples and SoundFonts | Yes |
| Render to WAV | Yes, saved in the song's folder |
| Battery level on screen | Yes |
| MIDI | No |
| PrintFX (needs ffmpeg) | No |

## Credits

- [Marc Nostromo](https://github.com/Mdashdotdashn/LittleGPTracker) made the original Little Piggy Tracker.
- [djdiskmachine](https://github.com/djdiskmachine/LittleGPTracker) and contributors maintain the version this port is based on.
- [isage (Ivan Epifanov)](https://github.com/isage/LittleGPTracker) wrote the first native Vita port, which this one builds on.

Free software under the [GPLv3 License](LICENSE). This project is not affiliated with or endorsed by Sony. PS Vita and the Sony logo are trademarks of Sony.
