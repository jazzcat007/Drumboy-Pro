# Melodic Performance Fork

This branch adds a monophonic, pitch-aware Note mode to the V1.10 application without changing the project or drumkit file formats. It does not modify the bootloader.

## Controls

1. Open `LAYER SONG` for the layer to play.
2. Hold the lower-right `S` (LAYER SONG) and tap the selected layer key again. The four top fields show NOTE ROOT, SCALE, OCTAVE, and PAGE.
3. Play the ten layer keys. They now address ten notes on the selected layer rather than ten different layers.
4. Turn the four knobs above the screen, left to right:
   - Encoder 1: root, C through B.
   - Encoder 2: chromatic, major, natural minor, Dorian, Mixolydian, major pentatonic, minor pentatonic.
   - Encoder 3: octave, C2 through C6.
   - Encoder 4: ten-key page, -4 through +4.
5. Hold the lower-right `S` and tap the selected layer again to leave Note mode.

Outside Note mode, pad triggering, layer selection, sequencer editing, and incoming MIDI retain their stock behavior.

## Playback and recording

- Pad sound is immediate. Recording is a separate write into the existing quantized live-record path, so the monitoring sound is not delayed to the grid.
- Melodic synth layers store the performed C2–C7 pitch in the existing beat `synthNote` field.
- Samples and drum synth layers store a performed offset in the existing beat `tune` field. The stock format limits this to ±12 semitones; notes beyond that range are safely clamped.
- Incoming MIDI notes play the selected layer chromatically while Note mode is displayed. MIDI output sends the performed pitch instead of the stock layer-trigger note.
- Performance configuration is runtime-only. Saving a project writes the unmodified V1.10 format, so stock firmware can still read it.

The first release is intentionally monophonic per layer. Pad/MIDI note-off gate-length capture and polyphonic voice allocation are not part of this branch.

## Build and verification

Requirements are CMake, Ninja, Python 3, a host C++ compiler, and a complete Arm GNU embedded toolchain. Run:

```sh
./scripts/build_firmware.sh
```

The script builds the application, generates `build/package/Drumboy_Pro_Fw_01_12.bin`, checks its header, version, payload length, flash padding, CRC-32, vector table, and application payload, then runs the host tests.

Use `Drumboy_Pro_Fw_01_12.bin` on the SD card. The boot screen and GLOBAL → ABOUT identify this build as V1.12. The factory bootloader's FAT reader rejects filenames of 32 characters, including the earlier name with the `_melodic` suffix.

No build or test command flashes a device.

## Hardware test gate

The V1.12 build and firmware package passed local verification. The revised Note mode controls were confirmed on a physical Drumboy Pro. MIDI input and a full hardware regression pass remain unverified.

Before installing it:

1. Make a complete copy of the microSD card.
2. Confirm the stock V1.10 package and `System/Image` directory are present in the backup.
3. Copy only the verified melodic package to the card root.
4. Keep the device on reliable power during the bootloader update.
5. Test stock drum triggering first, then Note mode playback, recording, project save/reload, samples, synths, and MIDI.

Do not flash the repository's experimental V2.00 bootloader. Do not use SWD/ST-Link for this package.

## Rollback

1. Power the unit off and remove the microSD card.
2. Remove the melodic update package from the card root if the bootloader has not already moved it.
3. Copy the official `02 Software/Firmware/Drumboy_Pro_Fw_01_10.bin` to the card root and restore the official `02 Software/Sd Card/System/Image` directory.
4. Reinsert the card and power on. The factory bootloader validates and installs the official package.
5. If any project was saved by this fork, its on-disk structure is still V1.10-compatible. If rolling back farther than V1.10, restore the pre-update project/drumkit copies from the full SD backup or `System/Backup`.

The application update region starts at `0x08020000`; the bootloader remains in sector 0 and is outside this build and package.
