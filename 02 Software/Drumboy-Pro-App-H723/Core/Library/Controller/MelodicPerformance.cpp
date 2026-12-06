#include "MelodicPerformance.h"

namespace melodic {
namespace {

struct ScaleDef {
    const char* name;
    uint8_t semitones[12];
    uint8_t size;
};

// Order follows Scale. The original seven entries keep their knob positions.
constexpr ScaleDef kScales[] = {
    {"CHROMATIC", {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}, 12},
    {"MAJOR", {0, 2, 4, 5, 7, 9, 11}, 7},
    {"MINOR", {0, 2, 3, 5, 7, 8, 10}, 7},
    {"DORIAN", {0, 2, 3, 5, 7, 9, 10}, 7},
    {"MIXOLYD", {0, 2, 4, 5, 7, 9, 10}, 7},
    {"MAJ PENTA", {0, 2, 4, 7, 9}, 5},
    {"MIN PENTA", {0, 3, 5, 7, 10}, 5},
    {"PHRYGIAN", {0, 1, 3, 5, 7, 8, 10}, 7},
    {"LYDIAN", {0, 2, 4, 6, 7, 9, 11}, 7},
    {"LOCRIAN", {0, 1, 3, 5, 6, 8, 10}, 7},
    {"HARM MIN", {0, 2, 3, 5, 7, 8, 11}, 7},
    {"MELOD MIN", {0, 2, 3, 5, 7, 9, 11}, 7},
    {"BLUES", {0, 3, 5, 6, 7, 10}, 6},
    {"ARABIAN", {0, 2, 4, 5, 6, 8, 10}, 7},
    {"ROMANIAN", {0, 2, 3, 6, 7, 9, 10}, 7},
    {"BALINESE", {0, 1, 3, 7, 8}, 5},
    {"HUNGAR 1", {0, 2, 3, 6, 7, 8, 11}, 7},
    {"HUNGAR 2", {0, 3, 4, 6, 7, 9, 10}, 7},
    {"ORIENTAL", {0, 1, 4, 5, 6, 9, 10}, 7},
    {"RAGA TODI", {0, 1, 3, 6, 7, 8, 11}, 7},
    {"CHINESE", {0, 4, 6, 7, 11}, 5},
    {"JAPAN 1", {0, 1, 5, 7, 8}, 5},
    {"JAPAN 2", {0, 2, 3, 7, 8}, 5},
    {"PERSIAN", {0, 1, 4, 5, 6, 8, 11}, 7},
    {"DIMINISHED", {0, 2, 3, 5, 6, 8, 9, 11}, 8},
    {"PHRYG DOM", {0, 1, 4, 5, 7, 8, 10}, 7},
    {"BYZANTINE", {0, 1, 4, 5, 7, 8, 11}, 7},
    {"SPAN PHRYG", {0, 1, 3, 4, 5, 6, 8, 10}, 8},
    {"NEAP MIN", {0, 1, 3, 5, 7, 8, 11}, 7},
    {"NEAP MAJ", {0, 1, 3, 5, 7, 9, 11}, 7},
    {"UKR DORIAN", {0, 2, 3, 6, 7, 9, 10}, 7},
};
static_assert(sizeof(kScales) / sizeof(kScales[0]) == static_cast<uint8_t>(Scale::Count),
              "Each scale must have semitone offsets");

constexpr bool validScales() {
    for (const auto& scale : kScales) {
        if (scale.size == 0 || scale.size > 12 || scale.semitones[0] != 0) return false;
        for (unsigned i = 1; i < scale.size; ++i) {
            if (scale.semitones[i] <= scale.semitones[i - 1] || scale.semitones[i] >= 12) return false;
        }
        unsigned length = 0;
        while (scale.name[length] != '\0') ++length;
        if (length == 0 || length > 10) return false;
    }
    return true;
}
static_assert(validScales(), "Scale intervals must ascend within one octave and labels must fit the screen");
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

bool inPlayableRange(const Note& note, bool melodicSynth) {
    if (melodicSynth) return note.midi >= 36 && note.midi <= 96;
    return note.midi >= 48 && note.midi <= 72;
}

RecordPosition quantizeRecord(uint16_t tick, uint16_t grid, uint16_t songEnd,
                              uint16_t loopStart, uint16_t loopEnd, bool playing) {
    const uint32_t snapped = grid ? ((uint32_t(tick) + grid / 2) / grid) * grid : tick;
    if (tick < loopEnd && snapped >= loopEnd) return {loopStart, playing};
    return {snapped < songEnd ? static_cast<uint16_t>(snapped) : uint16_t(0), false};
}

bool MidiHitQueue::push(MidiHit hit) {
    if (count_ == capacity) return false;
    hits_[(head_ + count_) % capacity] = hit;
    ++count_;
    return true;
}

bool MidiHitQueue::pop(MidiHit& hit) {
    if (count_ == 0) return false;
    hit = hits_[head_];
    head_ = (head_ + 1) % capacity;
    --count_;
    return true;
}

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
