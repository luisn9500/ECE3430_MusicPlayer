#include "PrecalculatedClockCycles.h"
#include "tone_pitch.h"

#define CYCLES(freq) (1000000 / freq)

const uint16_t loads[] = {
    CYCLES(NOTE_C4),
    CYCLES(NOTE_CS4),
    CYCLES(NOTE_D4 ),
    CYCLES(NOTE_DS4),
    CYCLES(NOTE_E4 ),
    CYCLES(NOTE_F4 ),
    CYCLES(NOTE_FS4),
    CYCLES(NOTE_G4 ),
    CYCLES(NOTE_GS4),
    CYCLES(NOTE_A4 ),
    CYCLES(NOTE_AS4),
    CYCLES(NOTE_B4 ),
    CYCLES(NOTE_C5 )
};