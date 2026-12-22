<div align="center">

<img src="docs/images/piggy-vita.png" width="560" alt="Piggy on the screen of a PS Vita">

# Little Piggy Tracker for PS Vita

**Make music on your PS Vita.**

[![Vita build](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml/badge.svg?branch=vita-port)](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml)

[Install](#install-from-zero) · [Controls](#controls) · [Manual](docs/wiki/What-is-LittlePiggyTracker.md) · [Problems?](#problems)

</div>

This is an unofficial PS Vita port of [Little Piggy Tracker](https://github.com/djdiskmachine/LittleGPTracker) (LittleGPTracker, "the Piggy"), a sample-based music tracker for handheld consoles. It works like [Little Sound DJ](https://www.littlesounddj.com/lsd/index.php) and came before the [M8 tracker](https://www.dirtywave.com).

Based on version **1.6.0-bacon20**.

> **Status: early test version.** It builds with VitaSDK, and loading, playing, saving and rendering were tested in a PC build with simulated Vita buttons. It still needs testing on real consoles. Back up your songs.

![The Song screen playing a demo song](docs/images/song-screen.png)

*The Song screen, from the PC test build at the Vita's resolution.*

## Install from zero

Already have VitaShell or VitaDeploy on your Vita? Skip to [Part 2](#part-2-install-the-piggy).

### Part 1: Prepare the Vita

A Vita only runs apps like this after you install custom firmware. You do this once.

> **Read this first.** Custom firmware changes the console permanently, and a failed install may not be recoverable. You do it at your own risk. Back up your saves, charge the Vita and keep it plugged in, and don't let it go to sleep during any step.
>
> These steps are a short version of [vita.hacks.guide](https://vita.hacks.guide/using-henlo). If your screen looks different, follow that guide.

1. **Check your firmware** in Settings > System > System Information.
   - **3.65, 3.68 or 3.74:** go to step 2.
   - **Any other version, with no custom firmware:** [update to 3.74](https://vita.hacks.guide/updating-firmware-(3.74)) first.
   - **Already modded:** don't update. Go to Part 2.
2. **Check your memory card.** On a first-generation Vita (PCH-1000) with no Sony memory card, [create an internal one](https://vita.hacks.guide/creating-an-internal-memory-card) when that guide tells you to.
3. **Unlock the Vita.** Open the Vita's browser, go to `http://jailbreak.psp2.dev`, and press **Unlock my Vita**, then **Unlock**. If it fails, see [troubleshooting](https://vita.hacks.guide/troubleshooting).
4. In the menu that opens, choose **Install henkaku**, then **Install VitaDeploy**, then **Exit**.
5. Open Settings > **HENkaku Settings** and turn on **Enable Unsafe Homebrew**.
6. **Make it permanent.** Open **VitaDeploy**, choose **Install a different OS**, then **Quick 3.65 Install**, and follow the screen. If it asks to move data from the internal card to the memory card, choose **No**. [Full page](https://vita.hacks.guide/installing-enso).

### Part 2: Install the Piggy

**On your computer**

1. Open the [Vita builds](https://github.com/egeorcan/LittleGPTracker-PSVita/actions/workflows/vita.yml?query=is%3Asuccess), click the newest one, and download **littlegptracker-vita** under *Artifacts*. You need to be signed in to GitHub.
2. Unzip it. You get `littlegptracker-vita.vpk` and a folder called `lgpt`.
3. For sounds and demo songs, download [lgpt-resources](https://github.com/djdiskmachine/lgpt-resources/archive/refs/heads/main.zip), unzip it, and move `samplelib` and the `lgpt_...` folders into your `lgpt` folder.

**On the Vita**

4. Open **VitaShell**. If you don't have it as an app, open VitaDeploy and use the VitaShell built into it.
5. Connect the Vita to the computer with a USB cable and press **SELECT**. The Vita's storage opens on the computer like a USB stick.
   <br>*If it shows an FTP address instead, press START and change "SELECT button" to USB.*
6. On the computer, copy `littlegptracker-vita.vpk` to the top of that drive, and copy the `lgpt` folder into the `data` folder.
7. Eject the drive on the computer, then close the USB connection on the Vita.
8. In VitaShell, open `ux0:`, select `littlegptracker-vita.vpk`, press **Cross** and confirm.
9. Go to the home screen and open **Piggy Tracker**.

When you're done, the files should look like this:

```
ux0:/data/lgpt/
├── config.xml
├── custom_font.xml
├── mapping.xml      optional, for extra buttons
├── samplelib/
└── lgpt_.../        your songs, one folder each
```

**First song:** pick a demo with the D-pad, press **Cross** to load it, then press **START** to play.

**Updating:** install the new `.vpk` over the old one. Your songs stay in `ux0:/data/lgpt/`, but back up that folder first.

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

## Learn it

- [What is Little Piggy Tracker](docs/wiki/What-is-LittlePiggyTracker.md) (full manual)
- [Quick-start guide](docs/wiki/quick_start_guide.md)
- [Configuration and colours](docs/LittlePiggyTrackerConf.md)
- [Tips and tricks](docs/wiki/tips_and_tricks.md)

## Problems?

- **No sounds or demo songs:** check that `samplelib` is directly inside `ux0:/data/lgpt/`, not in a second `lgpt` folder.
- **It crashes:** send the log at `ux0:/data/lgpt/lgpt.log` and the newest `.psp2dmp` file in `ux0:/data/`, and say what you were doing.
- **Something else on the Vita:** see [vita.hacks.guide](https://vita.hacks.guide/troubleshooting).

## Build it yourself

With [VitaSDK](https://vitasdk.org), Python 3 and Pillow installed:

```sh
cd projects
make PLATFORM=VITA
```

This makes `littlegptracker-vita.vpk`. GitHub also builds it on every push to `vita-port`. For other consoles and computers, use the [main project](https://github.com/djdiskmachine/LittleGPTracker).

## Credits

- [Marc Nostromo](https://github.com/Mdashdotdashn/LittleGPTracker) made the original Little Piggy Tracker.
- [djdiskmachine](https://github.com/djdiskmachine/LittleGPTracker) and contributors maintain the version this port is based on.
- [isage (Ivan Epifanov)](https://github.com/isage/LittleGPTracker) wrote the first native Vita port, which this one builds on.

Free software under the [GPLv3 License](LICENSE). This project is not affiliated with or endorsed by Sony. PS Vita and the Sony logo are trademarks of Sony.
