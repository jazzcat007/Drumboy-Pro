#include "MelodicPerformance.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

using melodic::Config;
using melodic::Scale;

static void testScalePresets() {
    static_assert(static_cast<unsigned>(Scale::Harmony) == 31, "Documented fixed preset count");
    Config c;
    for (unsigned i = 0; i < static_cast<unsigned>(Scale::Harmony); ++i) {
        assert(static_cast<unsigned>(c.scale) == i);
        assert(strlen(melodic::scaleName(c.scale)) <= 10);
        assert(melodic::mapPad(c, 0).midi == 60);
        for (int page = -1; page <= 1; ++page) {
            c.page = page;
            for (uint8_t pad = 1; pad < melodic::kPadCount; ++pad)
                assert(melodic::mapPad(c, pad - 1).midi < melodic::mapPad(c, pad).midi);
            if (page < 1) {
                const auto last = melodic::mapPad(c, melodic::kPadCount - 1).midi;
                c.page = page + 1;
                assert(last < melodic::mapPad(c, 0).midi);
            }
        }
        c.page = 0;
        melodic::stepScale(c, 1);
    }
    assert(c.scale == Scale::Harmony);
    assert(strcmp(melodic::scaleName(c.scale), "HARMONY") == 0);
    melodic::stepScale(c, 1);
    assert(c.scale == Scale::Chromatic);
    melodic::stepScale(c, -1);
    assert(c.scale == Scale::Harmony);
    melodic::stepScale(c, -1);
    assert(c.scale == Scale::UkrainianDorian);
    c.scale = Scale::HarmonicMinor;
    assert(melodic::mapPad(c, 6).midi == 71);
    assert(melodic::mapPad(c, 7).midi == 72);
    c.scale = Scale::Diminished;
    assert(melodic::mapPad(c, 7).midi == 71);
    assert(melodic::mapPad(c, 8).midi == 72);
    c.scale = Scale::JapaneseIn;
    assert(melodic::mapPad(c, 1).midi == 61);
    assert(melodic::mapPad(c, 5).midi == 72);
}

static void testHarmony() {
    Config c;
    c.scale = Scale::Harmony;
    assert(melodic::mapHarmonyPad(c, 0, 2, nullptr).midi == 62);
    assert(melodic::mapHarmonyPad(c, 2, 2, nullptr).midi == 66);  // F# in D major
    const int8_t minor[] = {0, 3, 7, -1};
    assert(melodic::mapHarmonyPad(c, 1, 2, minor).midi == 65);
    assert(melodic::mapHarmonyPad(c, 3, 2, minor).midi == 74);
    c.page = -1;
    assert(melodic::mapHarmonyPad(c, 9, 2, minor).midi == 57);
    c.page = 1;
    assert(melodic::mapHarmonyPad(c, 0, 2, minor).midi == 101);
    c.page = 0;
    const int8_t octaves[] = {0, 12, -1, -1};
    assert(melodic::mapHarmonyPad(c, 1, 0, octaves).midi == 72);
    assert(melodic::mapHarmonyPad(c, 2, 0, octaves).midi == 84);

    // Independent pitch oracle across page boundaries, including negative degrees.
    const int8_t seventh[] = {0, 3, 7, 10};
    for (int root = 0; root < 12; ++root) {
        for (int page = melodic::kMinPage; page <= melodic::kMaxPage; ++page) {
            c.page = page;
            for (int pad = 0; pad < melodic::kPadCount; ++pad) {
                int degree = page * melodic::kPadCount + pad;
                int octave = 0;
                while (degree < 0) { degree += 4; --octave; }
                while (degree >= 4) { degree -= 4; ++octave; }
                const int pitch = 60 + root + octave * 12 + seventh[degree];
                const auto note = melodic::mapHarmonyPad(c, pad, root, seventh);
                assert(note.midi == (pitch < 0 ? 0 : pitch > 127 ? 127 : pitch));
                assert(melodic::inPlayableRange(note, true) == (pitch >= 36 && pitch <= 96));
                assert(melodic::inPlayableRange(note, false) == (pitch >= 48 && pitch <= 72));
            }
        }
    }

    for (uint8_t chord = 0; chord <= 6; ++chord) {
        for (uint8_t root = 0; root < 12; ++root)
            assert(4 + strlen(melodic::rootName(root)) + strlen(melodic::harmonyChordLabel(chord)) <= 10);
    }
    assert(strcmp(melodic::harmonyChordLabel(0), " SCL") == 0);
    assert(strcmp(melodic::harmonyChordLabel(2), "MIN") == 0);

    const uint16_t eligible = (1u << 1) | (1u << 8);
    assert(melodic::resolveFollowLayer(8, eligible, 1u << 1, 10) == 8);   // preserve the chosen source
    assert(melodic::resolveFollowLayer(8, 1u << 1, 0, 10) == 1);   // previous source is now the follower
    assert(melodic::resolveFollowLayer(127, eligible, 1u << 8, 10) == 8);
    assert(melodic::resolveFollowLayer(-1, 0, eligible, 10) == -1);
    assert(melodic::stepFollowLayer(-1, eligible, 10, 1) == 1);
    assert(melodic::stepFollowLayer(-1, eligible, 10, -1) == 8);
    assert(melodic::stepFollowLayer(1, eligible, 10, 1) == 8);
    assert(melodic::stepFollowLayer(8, eligible, 10, 1) == 1);
    assert(melodic::stepFollowLayer(1, eligible, 10, -1) == 8);
    assert(melodic::stepFollowLayer(1, 0, 10, 1) == -1);
}

static void testHarmonyPreview() {
    const uint16_t positions[] = {0, 10, 19, 20, 90};
    for (uint16_t position : positions) {
        melodic::HarmonyPreview preview;
        assert(preview.step == 0);
        preview.consider(5, position, 0);  // disabled source step
        preview.consider(10, position, 1);
        preview.consider(20, position, 129);
        preview.consider(30, position, 0);
        assert(preview.step == (position < 20 ? 1 : 129));
    }
}

static void testProgressions() {
    melodic::Progression progression;
    const uint8_t majorMidi[] = {48, 55, 57, 53};
    const uint8_t majorChords[] = {0, 0, 1, 0};
    const uint8_t minorMidi[] = {48, 56, 51, 58};
    const uint8_t minorChords[] = {1, 0, 0, 0};
    for (uint8_t bar = 0; bar < melodic::kProgressionBars; ++bar) {
        progression = {};
        assert(melodic::progressionStep(progression, bar).midi == majorMidi[bar]);
        assert(melodic::progressionStep(progression, bar).chord == majorChords[bar]);
        progression.key = 2;
        assert(melodic::progressionStep(progression, bar).midi == majorMidi[bar] + 2);
        progression.key = 0;
        progression.minor = true;
        assert(melodic::progressionStep(progression, bar).midi == minorMidi[bar]);
        assert(melodic::progressionStep(progression, bar).chord == minorChords[bar]);
    }
    const uint16_t scaleMasks[] = {0xAB5, 0x5AD};
    for (uint8_t scale = 0; scale < 2; ++scale) {
        progression.minor = scale != 0;
        for (progression.preset = 0; progression.preset < melodic::kProgressionCount; ++progression.preset) {
            assert(strlen(melodic::progressionName(progression)) == 7);
            for (progression.key = 0; progression.key < melodic::kRootCount; ++progression.key) {
                for (uint8_t bar = 0; bar < melodic::kProgressionBars; ++bar) {
                    const auto step = melodic::progressionStep(progression, bar);
                    const uint8_t degree = (step.midi - progression.key) % 12;
                    const uint8_t third = step.chord ? 3 : 4;
                    assert(step.chord <= 1 && step.midi >= 48 && step.midi <= 70);
                    assert((scaleMasks[scale] & (1u << degree)) != 0);
                    assert((scaleMasks[scale] & (1u << ((degree + third) % 12))) != 0);
                    assert((scaleMasks[scale] & (1u << ((degree + 7) % 12))) != 0);
                }
            }
        }
    }
}

static void testPlayableRange() {
    for (unsigned pitch = 0; pitch < 128; ++pitch) {
        const auto note = melodic::mapMidi(pitch);
        assert(melodic::inPlayableRange(note, true) == (pitch >= 36 && pitch <= 96));
        assert(melodic::inPlayableRange(note, false) == (pitch >= 48 && pitch <= 72));
    }
}

static void testRecordPosition() {
    using melodic::quantizeRecord;
    assert(quantizeRecord(174, 50, 3200, 0, 3200, true).tick == 150);
    assert(quantizeRecord(175, 50, 3200, 0, 3200, true).tick == 200);
    const auto songLoop = quantizeRecord(1599, 200, 3200, 800, 1600, true);
    assert(songLoop.tick == 800 && songLoop.wrapped);
    const auto layerLoop = quantizeRecord(799, 200, 3200, 0, 800, true);
    assert(layerLoop.tick == 0 && layerLoop.wrapped);
    const auto stopped = quantizeRecord(3199, 200, 3200, 0, 3200, false);
    assert(stopped.tick == 0 && !stopped.wrapped);
    assert(quantizeRecord(65530, 400, 65535, 0, 65535, true).wrapped);
    const auto oddMeter = quantizeRecord(7200, 3200, 19200, 7200, 16800, true);
    assert(oddMeter.tick == 7200 && !oddMeter.wrapped);
    for (uint16_t tick = 7200; tick < 16800; ++tick) {
        const auto pos = quantizeRecord(tick, 3200, 19200, 7200, 16800, true);
        assert(pos.tick >= 7200 && pos.tick < 16800);
    }
}

static void testFollowPlayback() {
    using melodic::FollowPolicy;
    using melodic::followNote;
    constexpr int8_t major[] = {0, 4, 7, -1};
    constexpr uint16_t cMajor = 1 | (1 << 7);
    constexpr uint16_t fMajor = 6 | (1 << 7);
    assert(followNote(29, 0, nullptr, FollowPolicy::AsWritten) == 29);
    assert(followNote(29, 0, nullptr, FollowPolicy::Nearest) == -1);
    assert(followNote(29, cMajor, major, FollowPolicy::Nearest) == 28);
    assert(followNote(29, cMajor, major, FollowPolicy::MatchOnly) == -1);
    assert(followNote(31, cMajor, major, FollowPolicy::MatchOnly) == 31);
    assert(followNote(31, fMajor, major, FollowPolicy::Nearest) == 29);
    assert(followNote(29, fMajor, major, FollowPolicy::MatchOnly) == 29);
    assert(followNote(0, fMajor, major, FollowPolicy::Nearest) == 0);
    assert(followNote(60, 2, nullptr, FollowPolicy::Nearest) == 60);
    assert(followNote(29, 1, nullptr, FollowPolicy::MatchOnly) == 29);
    constexpr int8_t octave[] = {0, 12, -1, -1};
    assert(followNote(30, cMajor, octave, FollowPolicy::Nearest) == 24);
}

static void testMidiBurst() {
    melodic::MidiHitQueue queue;
    melodic::MidiHit hit;
    assert(!queue.pop(hit));
    for (uint8_t i = 0; i < queue.capacity; ++i) assert(queue.push({2, i}));
    assert(!queue.push({3, 99}));
    for (uint8_t i = 0; i < queue.capacity; ++i) {
        assert(queue.pop(hit) && hit.layer == 2 && hit.pitch == i);
        assert(queue.push({3, static_cast<uint8_t>(i + 36)}));
    }
    for (uint8_t i = 0; i < queue.capacity; ++i)
        assert(queue.pop(hit) && hit.layer == 3 && hit.pitch == i + 36);
    assert(queue.push({4, 60}));
    queue.clear();
    assert(!queue.pop(hit));
}

int main() {
    testScalePresets();
    testHarmony();
    testHarmonyPreview();
    testProgressions();
    testPlayableRange();
    testRecordPosition();
    testMidiBurst();
    testFollowPlayback();
    Config c;
    assert(melodic::mapPad(c, 0).midi == 60);
    assert(melodic::mapPad(c, 9).midi == 69);

    melodic::stepPage(c, 1);
    assert(melodic::mapPad(c, 0).midi == 70);
    melodic::stepPage(c, -1);

    c.scale = Scale::Major;
    assert(melodic::mapPad(c, 0).midi == 60);
    assert(melodic::mapPad(c, 6).midi == 71);
    assert(melodic::mapPad(c, 7).midi == 72);
    assert(melodic::mapPad(c, 9).midi == 76);

    c.root = 2;
    c.scale = Scale::NaturalMinor;
    assert(melodic::mapPad(c, 0).midi == 62);
    assert(melodic::mapPad(c, 2).midi == 65);

    c.root = 0;
    c.scale = Scale::Chromatic;
    c.page = -1;
    assert(melodic::mapPad(c, 0).midi == 50);
    assert(melodic::mapPad(c, 9).midi == 59);

    assert(melodic::mapMidi(36).synth == 0);
    assert(melodic::mapMidi(96).synth == 60);
    assert(melodic::mapMidi(48).sampleTune == -12);
    assert(melodic::mapMidi(60).sampleTune == 0);
    assert(melodic::mapMidi(72).sampleTune == 12);
    assert(melodic::mapMidi(100).sampleTune == 12);

    for (int i = 0; i < 20; ++i) melodic::stepRoot(c, 1);
    assert(c.root == 8);
    for (int i = 0; i < 20; ++i) melodic::stepOctave(c, -1);
    assert(c.octave == melodic::kMinOctave);
    for (int i = 0; i < 20; ++i) melodic::stepPage(c, 1);
    assert(c.page == melodic::kMaxPage);

    puts("melodic performance tests passed");
    return 0;
}
