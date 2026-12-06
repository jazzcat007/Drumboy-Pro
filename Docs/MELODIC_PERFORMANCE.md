# Melodic Performance Fork

This branch adds a monophonic, pitch-aware Note mode to the V1.10 application without changing the project or drumkit file formats. It does not modify the bootloader.

## Controls

1. Open `LAYER SONG` for the layer to play.
2. Hold the lower-right `S` (LAYER SONG) and tap the selected layer key again. The four top fields show NOTE ROOT, SCALE, OCTAVE, and PAGE.
3. Play the ten layer keys. They now address ten notes on the selected layer rather than ten different layers.
4. Turn the four knobs above the screen, left to right:
   - Encoder 1: root, C through B.
   - Encoder 2: 31 scale presets. The original seven come first, followed by 24 additional choices.
   - Encoder 3: octave, C2 through C6.
   - Encoder 4: ten-key page, -4 through +4.
5. Hold the lower-right `S` and tap the selected layer again to leave Note mode.

The OXI One inspired our choice of 31 scale presets. The note layouts are implemented in the Drumboy firmware. [OXI One manual and support](https://oxiinstruments.com/support)

For names with multiple conventions, this build uses ascending melodic minor, whole–half diminished, Hungarian minor for Hungarian 1, Hungarian major for Hungarian 2, In for Japan 1, and Hirajoshi for Japan 2. Romanian and Ukrainian Dorian share the same intervals in this build. The SCALE knob changes the pad layout for new notes.

Outside Note mode, pad triggering, layer selection, sequencer editing, and incoming MIDI retain their stock behavior.

## Playback and recording

- Pad sound is immediate. Recording is a separate write into the existing quantized live-record path, so the monitoring sound is not delayed to the grid.
- Melodic synth layers store the performed C2–C7 pitch in the existing beat `synthNote` field.
- Samples and drum synth layers store a ±12 semitone offset from C4 in the existing beat `tune` field. Pads and MIDI notes outside a layer's range stay silent. Change octave or page if you reach the end of the range.
- Incoming MIDI notes play the selected layer chromatically with MIDI note input enabled. Note mode queues up to 16 incoming hits and drops further hits if the queue is full. Velocity and Note Off do not control these one-shot hits.
- Live Note mode hits send the performed pitch when MIDI note output is enabled. Sequenced playback uses the stock layer-trigger mapping.
- Wait for any count-in to finish before recording pitched notes. An overdub changes the pitch at an occupied step and keeps its other settings. At capacity, a bank can still overdub occupied steps.
- Leaving Layer Song restores normal pad behavior. Switching layers within Layer Song keeps Note mode active.
- Performance configuration is runtime-only. Saving a project writes the unmodified V1.10 format, so stock firmware can still read it.

The first release is intentionally monophonic per layer. Pad/MIDI note-off gate-length capture and polyphonic voice allocation are not part of this branch.

## Build and verification

Requirements are CMake, Ninja, Python 3, a host C++ compiler, and a complete Arm GNU embedded toolchain. Run:

```sh
./scripts/build_firmware.sh
```

The script builds the application, generates `build/package/Drumboy_Pro_Fw_01_14.bin`, checks its header, version, payload length, flash padding, CRC-32, vector table, and application payload, then runs the host tests.

Use `Drumboy_Pro_Fw_01_14.bin` on the SD card. The updater reads the numeric V1.14 package header. Once the application starts, the startup screen and GLOBAL → ABOUT show **MELODIC R3 / BASE V1.10**.

**Melodic r3** (source tag `melodic-r3`) is the fork revision. **V1.10** is the Randomwaves application it is based on. The package version is a separate number for the updater. Keep the short filename because the factory bootloader's FAT reader rejects filenames of 32 characters. The earlier V1.14 test package has the same filename, so check About after installing to confirm that it shows Melodic r3.

No build or test command flashes a device.

## Hardware test gate

V1.14 passed local verification. The revised Note mode controls were confirmed on V1.12 hardware. The V1.14 hardware checks are pending, including MIDI input and output, overdubs across a loop boundary, and switching between Note mode and ordinary layer triggers.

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
