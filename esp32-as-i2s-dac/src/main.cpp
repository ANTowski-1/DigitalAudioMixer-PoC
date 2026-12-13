#include <Arduino.h>
#include <AudioTools.h>
#include <rushE.h> // not included in repo, convert .mdi file using "xxd -i in.mid > out.h"
#include <TinyInstrumentsAudioTools.h>
#include "samples/GrandPianoSmall.h"
#include "MidiFileParser.h"

#define TI_MAX_VOICES 16
using namespace audio_tools;

GeneralMidiBank instruments;
SampleSynthesizer synth;
SampleSynthesizerStream in(synth);
AnalogAudioStream out;
VolumeOutput volume(out);
StreamCopy copier(out, in);
MemoryStream midi_file(Rush_E_mid, Rush_E_mid_len);
midi::MidiFileParser parser;
uint8_t buffer[256];


bool event_pending =false;
uint32_t event_due_ms =0;
midi::midi_midi_event event;
uint32_t start_ms = 0;
double song_ms = 0;
int note_count = 0;
double us_per_quarter = 500000;

AudioInfo outputCfg(16000, 1, 8);

void setupInstruments() {
    GeneralMidiBank::SampleSets sets;
    sets.piano = &GrandPianoSmall();
    instruments.begin(synth, sets);
}

void feedParser() {
    int space = parser.availableForWrite();
        if (space >= (int)sizeof(buffer) && midi_file.available() > 0) {
            size_t len = midi_file.readBytes(buffer, sizeof(buffer));
            parser.write(buffer, len);
        }
}


void play(const midi::midi_midi_event& e) {
    switch (e.status) {
        case midi::MIDI_STATUS_NOTE_ON:
            synth.noteOn(e.channel, e.param1, e.param2);
            if (e.param2 > 0) note_count++;
            break;
        case midi::MIDI_STATUS_NOTE_OFF:
            synth.noteOff(e.channel, e.param1);
            break;
        case midi::MIDI_STATUS_CC:
            synth.controlChange(e.channel, e.param1, e.param2);
            break;
        case midi::MIDI_STATUS_PGM_CHANGE:
            synth.programChange(e.channel, e.param1);
            break;
        case midi::MIDI_STATUS_PITCH_BEND:
            synth.pitchBend(e.channel, (e.param2 << 7) | e.param1);
            break;
        default:
            break;
    }
}

void processMidiFiles() {
    feedParser();
    while (true) {
        if (!event_pending) {
            auto& state = parser.parse();
            if (state.status == midi::MIDI_PARSER_EOB || state.status == midi::MIDI_PARSER_ERROR) {
                if (midi_file.available() > 0) return;
                Serial.printf("end of the midi file: %d notes, %u s\n", note_count, (unsigned)(song_ms/1000));
                synth.allNotesOff();
                midi_file.begin();
                parser.begin(false);
                song_ms = 0;
                note_count = 0;
                us_per_quarter = 683333;
                start_ms = millis() + 2000;
            }
            double division = state.header.time_division > 0 ? state.header.time_division : 480;
            song_ms += state.timeInTicks() * us_per_quarter / division / 1000;
            if (state.status == midi::MIDI_PARSER_TRACK_META && state.meta.type == midi::MIDI_META_SET_TEMPO)
                us_per_quarter = state.tempo;
            if (state.status != midi::MIDI_PARSER_TRACK_MIDI) continue;
            event = state.midi;
            event_due_ms = (uint32_t)song_ms;
            event_pending = true;
        }
        if ((int32_t)(millis() - start_ms) < (int32_t)event_due_ms) return;
        play(event);
        event_pending = false;
    }
}


void setup(){
    Serial.begin(115200);
    AudioToolsLogger.begin(Serial, AudioToolsLogLevel::Warning);
    setupInstruments();

    auto cfg = out.defaultConfig(TX_MODE); // zmienić na 8 bitów!!
    cfg.copyFrom(outputCfg);
    cfg.bits_per_sample = 8;
    out.begin(cfg);
    in.begin(cfg);

    volume.volume(0.3);

    midi_file.begin();
    parser.begin(false);
    start_ms = millis();
}

void loop() {
    processMidiFiles();
    copier.copy();
}