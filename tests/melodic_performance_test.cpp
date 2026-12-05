#include "MelodicPerformance.h"

#include <assert.h>
#include <stdio.h>

using melodic::Config;
using melodic::Scale;

int main() {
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
