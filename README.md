# Gunplay Audio Enhancer

Native AML plugin for **GTA San Andreas Android 2.10 ARM64**.

## Current implementation (0.1)

- Hooks the game's native CAEWeaponAudioEntity::PlayGunSounds function by its exported C++ symbol.
- Keeps the game's own weapon samples, distance attenuation, far/echo layers, and sound priority handling.
- Adds a subtle global pitch profile and deterministic per-shot pitch variation to supported gunfire events.
- Creates its own editable INI through AML.

This first implementation is deliberately engine-native. It does **not** claim to ship replacement firearm recordings or a new convolution reverb system. Those require a verified audio-bank replacement path or a separate spatial audio backend; neither is assumed here.

## Target

- GTA SA Android 2.10, ARM64
- AML 2.10-compatible installation
- Android NDK r27.3
- AML PSDK headers for GTA SA 2.10 64-bit

## Build

~~~sh
git submodule update --init --recursive
sdkmanager "ndk;27.3.13750724"
ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk
~~~

GitHub Actions builds the ARM64 shared library and packages it with the config.

## Install

Copy:
- libGunplay64.so to GTA SA's AML mods/ folder.
- net.owendisifredicia.gunplay.ini to AML's configs/ folder.

## Config

~~~ini
[Gunplay]
Enabled=1
PitchMultiplier=0.985
PitchVariation=0.012
~~~

- Enabled: enables/disables the pitch profile.
- PitchMultiplier: global pitch multiplier, clamped to 0.85–1.15.
- PitchVariation: per-shot pitch variation, clamped to 0–0.05.

## Test status

Source and CI workflow are prepared. Runtime behavior still needs an in-game test on GTA SA 2.10 ARM64 + AML. Do not treat an artifact as device-verified until that test is completed.
