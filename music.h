#ifndef music_h
#define music_h

#include "tone_pitch.h"

typedef struct n {
    const char Name[4]; //Fits CS1 for example
    uint32_t Freq;
    uint32_t Length; // 1 = quarter note, 2 = half note, 4 = whole note
} Note;

typedef struct s{
    const char* Name;
    const Note* Notes;
    uint32_t Length;
} Song;

#define QUARTER_NOTE_LOAD 8000000
#define QUARTER 1
#define HALF 2
#define WHOLE 4

#endif