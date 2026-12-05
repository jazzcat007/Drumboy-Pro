#include "MelodicPerformance.h"

namespace melodic {
namespace {

struct ScaleDef {
    const char* name;
    const uint8_t* semitones;
    uint8_t size;
};

constexpr uint8_t kChromatic[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
constexpr uint8_t kMajor[] = {0, 2, 4, 5, 7, 9, 11};
constexpr uint8_t kNaturalMinor[] = {0, 2, 3, 5, 7, 8, 10};
constexpr uint8_t kDorian[] = {0, 2, 3, 5, 7, 9, 10};
constexpr uint8_t kMixolydian[] = {0, 2, 4, 5, 7, 9, 10};
constexpr uint8_t kMajorPentatonic[] = {0, 2, 4, 7, 9};
constexpr uint8_t kMinorPentatonic[] = {0, 3, 5, 7, 10};
constexpr ScaleDef kScales[] = {
    {"CHROMATIC", kChromatic, 12}, {"MAJOR", kMajor, 7}, {"MINOR", kNaturalMinor, 7},
    {"DORIAN", kDorian, 7}, {"MIXOLYD", kMixolydian, 7}, {"MAJ PENTA", kMajorPentatonic, 5},
    {"MIN PENTA", kMinorPentatonic, 5},
};
constexpr const char* kRoots[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};

int clampInt(int value, int lo, int hi) { return value < lo ? lo : (value > hi ? hi : value); }

int floorDiv(int value, int divisor) {
    int quotient = value / divisor;
    if ((value < 0) && ((value % divisor) != 0)) --quotient;
    return quotient;
}

Note fromMidi(int midi) {
    midi = clampInt(midi, 0, 127);
    Note out;
    out.midi = static_cast<uint8_t>(midi);
    out.synth = static_cast<uint8_t>(clampInt(midi - 36, 0, 60));
    out.sampleTune = static_cast<int8_t>(clampInt(midi - 60, -12, 12));
    return out;
}

}  // namespace

Note mapPad(const Config& config, uint8_t pad) {
    const ScaleDef& def = kScales[static_cast<uint8_t>(config.scale) < static_cast<uint8_t>(Scale::Count)
                                      ? static_cast<uint8_t>(config.scale)
                                      : 0];
    const int degree = static_cast<int>(pad % kPadCount) + static_cast<int>(config.page) * kPadCount;
    const int scaleOctave = floorDiv(degree, def.size);
    const int scaleIndex = degree - scaleOctave * def.size;
    const int base = (static_cast<int>(config.octave) + 1) * 12 + (config.root % kRootCount);
    return fromMidi(base + scaleOctave * 12 + def.semitones[scaleIndex]);
}

Note mapMidi(uint8_t midiNote) { return fromMidi(midiNote); }

void stepRoot(Config& config, int8_t direction) {
    config.root = static_cast<uint8_t>((config.root + kRootCount + (direction >= 0 ? 1 : -1)) % kRootCount);
}

void stepScale(Config& config, int8_t direction) {
    const int count = static_cast<int>(Scale::Count);
    int value = static_cast<int>(config.scale) + (direction >= 0 ? 1 : -1);
    if (value < 0) value = count - 1;
    if (value >= count) value = 0;
    config.scale = static_cast<Scale>(value);
}

void stepOctave(Config& config, int8_t direction) {
    config.octave = static_cast<int8_t>(clampInt(config.octave + (direction >= 0 ? 1 : -1), kMinOctave, kMaxOctave));
}

void stepPage(Config& config, int8_t direction) {
    config.page = static_cast<int8_t>(clampInt(config.page + (direction >= 0 ? 1 : -1), kMinPage, kMaxPage));
}

const char* scaleName(Scale scale) {
    const uint8_t index = static_cast<uint8_t>(scale);
    return kScales[index < static_cast<uint8_t>(Scale::Count) ? index : 0].name;
}

const char* rootName(uint8_t root) { return kRoots[root % kRootCount]; }

}  // namespace melodic
