#pragma once

#include <stdint.h>

namespace melodic {

enum class Scale : uint8_t {
    Chromatic = 0,
    Major,
    NaturalMinor,
    Dorian,
    Mixolydian,
    MajorPentatonic,
    MinorPentatonic,
    Count
};

struct Config {
    bool active = false;
    uint8_t root = 0;       // C = 0 .. B = 11
    Scale scale = Scale::Chromatic;
    int8_t octave = 4;      // scientific pitch notation; C4 = MIDI 60
    int8_t page = 0;        // ten keys per page
};

struct Note {
    uint8_t midi;           // 0 .. 127
    uint8_t synth;          // Drumboy's C2 .. C7 representation (0 .. 60)
    int8_t sampleTune;      // stock per-beat sample/drum range (-12 .. +12)
};

constexpr uint8_t kPadCount = 10;
constexpr uint8_t kRootCount = 12;
constexpr int8_t kMinOctave = 2;
constexpr int8_t kMaxOctave = 6;
constexpr int8_t kMinPage = -4;
constexpr int8_t kMaxPage = 4;

Note mapPad(const Config& config, uint8_t pad);
Note mapMidi(uint8_t midiNote);
void stepRoot(Config& config, int8_t direction);
void stepScale(Config& config, int8_t direction);
void stepOctave(Config& config, int8_t direction);
void stepPage(Config& config, int8_t direction);
const char* scaleName(Scale scale);
const char* rootName(uint8_t root);

}  // namespace melodic
