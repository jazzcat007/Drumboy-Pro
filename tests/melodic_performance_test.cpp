#include "MelodicPerformance.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

using melodic::Config;
using melodic::Scale;

static void testScalePresets() {
    static_assert(static_cast<unsigned>(Scale::Count) == 31, "Documented preset count");
    Config c;
    for (unsigned i = 0; i < static_cast<unsigned>(Scale::Count); ++i) {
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
    assert(c.scale == Scale::Chromatic);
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
    testPlayableRange();
    testRecordPosition();
    testMidiBurst();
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
