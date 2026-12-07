# Melodic Performance Fork

This branch adds a monophonic, pitch-aware Note mode to the V1.10 application and keeps project and drumkit files readable by stock V1.10.

## Controls

1. Open `LAYER SONG` for the layer to play.
2. Hold the lower-right `S` (LAYER SONG) and tap the selected layer key again. The four top fields show NOTE ROOT, SCALE, OCTAVE, and PAGE.
3. Play the ten layer keys. They now address ten notes on the selected layer rather than ten different layers.
4. Turn the four knobs above the screen, left to right:
   - Encoder 1: root, C through B.
   - Encoder 2: 31 fixed scale presets and Harmony. The original seven keep their positions.
   - Encoder 3: octave, C2 through C6.
   - Encoder 4: ten-key page, -4 through +4. At C4 in Chromatic, page +1 starts at B-flat4. Lit pads show the pitches in range.
5. Hold the lower-right `S` and tap the selected layer again to leave Note mode.

The OXI One inspired our choice of 31 scale presets. The note layouts are implemented in the Drumboy firmware. [OXI One manual and support](https://oxiinstruments.com/support)

For names with multiple conventions, this build uses ascending melodic minor, whole–half diminished, Hungarian minor for Hungarian 1, Hungarian major for Hungarian 2, In for Japan 1, and Hirajoshi for Japan 2. Romanian and Ukrainian Dorian share the same intervals in this build. The SCALE knob changes the pad layout for new notes.

Outside Note mode, use the usual pad triggering, layer selection, sequencer editing and MIDI controls. Sequencer changes also apply outside Note mode. Swing avoids a duplicate hit in a one-step bank, and layer positions are evaluated before triggering so Harmony works in either layer order.

## Harmony

1. Put a melody on a melodic synth layer in the current song bank. Select a different layer as the instrument you want to play, then enter Note mode.
2. Turn **SCALE** counterclockwise one step from **CHROMATIC** to **HARMONY**. The first knob becomes **FOLLOW**. Turn it to choose another melodic synth layer. If Harmony needs to pick a source automatically, it prefers a layer with a written note in the active loop. On a melodic synth follower, your choice stays assigned even if its part is emptied or the guide layer changes instrument type.
3. Tap the pads while stopped to audition the source at the playhead. Before its first usable step, you hear that first step. The preview respects the source layer’s loop, shift, and swing. Audition plays without writing notes.
4. Press **PLAY**. The pads pick up the last usable guide step at or before the playhead and keep that harmony through rests. If playback starts before the first guide step, the pads wait for that step. A muted source can still lead. **OCTAVE** and **PAGE** control the register.

FOLLOW shows the source and mapping. `L02 D SCL` means a major scale rooted on D. `L02 DMIN` means D-minor chord tones from a written arpeggio. `NO GUIDE` means the assigned layer is unavailable or has no usable guide steps in the active loop. `WAIT` means a guide step is still ahead of the playhead.

Harmony follows the active bank. Recording stores the pitches you actually play. Incoming MIDI keeps its absolute pitches.

On a melodic synth follower, the second lower encoder sets **TONES** for live pads and sequenced following.

- **CHORD** uses the written arp's chord tones. A single guide note supplies a major scale rooted on that note.
- **ROOT + 5TH** uses the guide's root and a perfect fifth, including with single notes and octave arps.
- **ROOT** uses the root across octaves. Use **OCTAVE** or **PAGE** to bring the live pads into range.

The first lower encoder sets **FOLLOW OUT** for the written sequence.

- **AS WRITTEN** plays the stored melody. **TONES** still shapes the live pads.
- **NEAREST** moves each scheduled attack to the closest allowed note. Ties go down.
- **MATCH ONLY** plays matching attacks and turns off-notes into rests.
- **SNAP UP** and **SNAP DOWN** keep matching notes and move off-notes in the chosen direction. An attack becomes a rest if there's no match in range in that direction.

For example, with **CHORD** over C major, a written F becomes G with **SNAP UP** or E with **SNAP DOWN**. On a bass layer, try **ROOT + 5TH** and **NEAREST** while a second follower plays freely with **CHORD**.

For a follower arp, these settings apply to its root at onset. The arp keeps its own shape. Sequenced followers play their saved notes whenever no guide is available, including before the first guide step. Live Harmony pads wait for a guide. Switching to **AS WRITTEN** restores playback of the saved pitches at any time. Saving a project stores each melodic synth follower’s **FOLLOW**, **FOLLOW OUT**, and **TONES** in spare bytes of its existing layer record. Stock V1.10 plays the written pitches and clears the Harmony settings if it saves the project.

## Progression presets

1. Stop playback and enter Note mode on a melodic synth layer. Use an empty pattern with room for four bars.
2. Press **ADD** (the solid dot) to open the progression picker. From left to right, the upper knobs are **KEY**, **SCALE**, **BANK**, and **PROG**. Below them are **ARP ORDER**, **NOTES**, **GATE**, and the **WRITE BARS** status field. Choose **CLASSIC** for the eight original progressions, or browse five presets each in **TECHNO**, **HOUSE**, **LO-FI**, **SYNTHWAVE**, **AMBIENT**, and **HIP-HOP**.
3. In a genre bank, **SCALE** starts in automatic mode. **AUTO MAJOR** or **AUTO MINOR** shows the selected preset's home mode. Turn the knob to browse only major or only minor presets. Some presets use borrowed chords as part of their sound. The preset supplies a suggested key until you turn **KEY**. After that, your key stays in place as you browse or change banks.
4. Turn **PROG** past the last preset, or back one click from the first, for **SHUFFLE**. The field shows the selected preset's name. Turn away and back to draw again. Shuffle stays in the current genre and scale filter. A filter with one match will always pick that preset.
5. Lower knobs two and three set **NOTES** (2, 3, 4, 6, or 8 attacks per bar) and **GATE** (5–100% of each note's time slot, in 5% steps). Defaults are 3 attacks and 50% gate. **NOTES** shows both the attack count and the size of the largest chord, for example **3 / 4 TONE**. Choose **UP** and **4** notes to hear all four tones of a minor seventh. **RANDOM** arp order can repeat a tone.
6. When **WRITE BARS** says **PRESS ADD**, press **ADD** again to write. Press **CLEAR** (the open circle) to leave the picker without writing.

Try **HOUSE → DEEP**. In its suggested D minor, it writes Dm7, Am7, Bb, and C. Try **CLASSIC → MAJOR → 1-5-6-4** in C for C, G, Am, and F. Each chord writes one arpeggio step at the start of its bar. Use Layer Song to edit the written steps. Song loop and shift settings still govern where you hear them.

The genre presets use stock major and minor triads, fifths, suspended fourths, and minor sevenths. The stock arp stores a chord type, with up to four tones in a shape. Ninths, add9, diminished, and half-diminished would need additional shapes. The presets use the existing project format and stock arp playback.

The picker shows **BANK USED** when the pattern already has steps, **STOP FIRST** when playback or recording is active or armed, and **CHECK LOOP** when any of the four attacks falls outside playback. To try several presets while keeping each part, use different empty layers or pattern banks.

For a silent Harmony guide, mute the generated layer and select it with **FOLLOW** on another melodic layer. Harmony follows all chord tones written in the arp, even when **NOTES** is set to play fewer attacks. The stock **PROB** control in **LAYER INST** can skip a whole arp. It applies across the layer's banks and leaves the written chord available to Harmony. **NOTES** and **GATE** are saved per step.

## Playback and recording

- Pad sound is immediate. Recording is a separate write into the existing quantized live-record path, so the monitoring sound is not delayed to the grid.
- Melodic synth layers store the performed C2–C7 pitch in the existing beat `synthNote` field.
- Samples and drum synth layers store a ±12 semitone offset from C4 in the existing beat `tune` field. Pads and MIDI notes outside a layer's range stay silent. Change octave or page if you reach the end of the range.
- Incoming MIDI notes play the selected layer chromatically with MIDI note input enabled. Note mode queues up to 16 incoming hits and drops further hits if the queue is full. Velocity and Note Off do not control these one-shot hits.
- Live Note mode hits send the performed pitch when MIDI note output is enabled. Sequenced playback uses the stock layer-trigger mapping. When two layers share a held MIDI pitch and channel, the second layer does not send another Note On. Note Off is sent once the final layer releases it.
- Wait for any count-in to finish before recording pitched notes. An overdub changes the pitch at an occupied step and keeps its other settings. At capacity, a bank can still overdub occupied steps.
- Leaving Layer Song restores normal pad behavior. Switching layers within Layer Song keeps Note mode active.
- Note mode root, scale, octave, page and progression picker settings are session controls. Written notes and Harmony routes are saved with the project.

The first release is intentionally monophonic per layer. Pad/MIDI note-off gate-length capture and polyphonic voice allocation are not part of this branch.

## Build and verification

Requirements are CMake, Ninja, Python 3, a host C++ compiler, and a complete Arm GNU embedded toolchain. Run:

```sh
./scripts/build_firmware.sh
```

The script builds the application, generates `build/package/r13/Drumboy_Pro_Fw_01_24.bin`, checks its header, version, payload length, flash padding, CRC-32, vector table, and application payload, then runs the host tests.

Melodic r13 uses updater version V1.24 and ships as `Drumboy_Pro_Fw_01_24.bin`. The earlier r13 development build used V1.23. Use one update package at a time in the card root. **GLOBAL → ABOUT** shows **R13 BASE 1.10 V1.24** after installing the public build.

The build reads the fork revision, upstream base and numeric updater version from `MelodicVersion.h`. The package filename and About screen use the same updater version.

No build or test command flashes a device.

## Hardware test gate

Use this order for the r13 hardware check.

1. Confirm **R13 BASE 1.10 V1.24** in **GLOBAL → ABOUT**. Check ordinary drum pads and Layer Song editing, including swing, fills, loop and shift.
2. Test Note mode on a synth and a sample. Page until some pads are out of range. Check that lit pads match the notes you can play. Record slightly ahead of the grid in a one-step pattern and check the live hit and the next lap. Repeat in 3/4 with an offset loop start.
3. Check that the third and fourth upper knobs select **BANK** and **PROG**. Check that the first three lower knobs select **ARP ORDER**, **NOTES**, and **GATE**. Generate C major **1-5-6-4** in **CLASSIC**, with **DOWN**, **2** notes, and **25 PCT** gate. Verify the four arps descend with short gates. In an empty pattern, choose **HOUSE → DEEP**, use D minor, and set **UP** and **4** notes. Confirm the first bar plays D, F, A, and C. Turn **KEY**, browse another preset, and confirm your key stays set. Try the major-only filter and enter **SHUFFLE** twice. Check that the name stays steady until you turn **PROG**. Cancel with **CLEAR** and confirm nothing was written. Save and reload a written part and confirm its settings in Layer Song.
4. Mute a C-major guide. Play the follower pads with **CHORD**, **ROOT + 5TH**, and **ROOT**. With a written F in the follower and **TONES** set to **CHORD**, compare **SNAP UP** (G), **SNAP DOWN** (E), and **AS WRITTEN** (F). Try a second follower with a different **TONES** setting. Start before a delayed guide note and check that the follower plays its written pitch until the guide starts. Restart mid-loop after a guide note and check that the follower immediately uses it. Switch to an empty guide bank or convert the guide to a sample layer. Check **NO GUIDE** and confirm the follower still plays. Save and reload the project and check both followers’ settings.
5. Check MIDI with a monitor. Record incoming notes around grid and bank boundaries. With a long outgoing note held, switch the output channel, then disable note output during another hit. Check that each Note Off uses the original pitch and channel.
6. Save a test project copy in Melodic r13 and reopen it under stock V1.10. Check the drum part, sample tuning, written synth pitches, arpeggios, fills and loops. Save that copy in stock V1.10 and reopen it in Melodic r13 to check that Harmony settings return to defaults. Record the hardware revision and package hash with your results.

Before installing it:

1. Make a complete copy of the microSD card.
2. Confirm the stock V1.10 package and `System/Image` directory are present in the backup.
3. Copy only the verified melodic package to the card root.
4. Keep the device on reliable power during the application update.
5. Test stock drum triggering first, then Note mode playback, recording, project save/reload, samples, synths, and MIDI.

Do not flash the repository's experimental V2.00 bootloader. Do not use SWD/ST-Link for this package.

## Rollback

To return to a public fork build, use [Melodic r12 V1.23](https://github.com/jazzcat007/Drumboy-Pro/releases/tag/melodic-r12) or [Melodic r10 V1.21](https://github.com/jazzcat007/Drumboy-Pro/releases/tag/melodic-r10) as the package in step 3.

1. Power the unit off and remove the microSD card.
2. Remove the melodic update package from the card root if the bootloader has not already moved it.
3. Copy the official `02 Software/Firmware/Drumboy_Pro_Fw_01_10.bin` to the card root and restore the official `02 Software/Sd Card/System/Image` directory.
4. Reinsert the card and power on. The factory bootloader validates and installs the official package.
5. If any project was saved by this fork, its on-disk structure is still V1.10-compatible. If rolling back farther than V1.10, restore the pre-update project/drumkit copies from the full SD backup or `System/Backup`.

The application update region starts at `0x08020000`; the bootloader remains in sector 0 and is outside this build and package.
