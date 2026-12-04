#pragma once

typedef enum {
    WHOLE_D   = 1500,
    WHOLE     = 1000,
    HALF_D    = 750,
    HALF      = 500,
    QUARTER_D = 375,
    QUARTER   = 250,
    EIGHTH_D  = 188,
    EIGHTH    = 125
    

} NoteDuration;

typedef enum {
    // Перша октава (C4–B4)
    SILEN = 0,
    N_C4  = 262,
    N_CS4 = 277,
    N_D4  = 294,
    N_DS4 = 311,
    N_E4  = 330,
    N_F4  = 349,
    N_FS4 = 370,
    N_G4  = 392,
    N_GS4 = 415,
    N_A4  = 440,
    N_AS4 = 466,
    N_B4  = 494,

    // Друга октава (C5–B5)
    N_C5  = 523,
    N_CS5 = 554,
    N_D5  = 587,
    N_DS5 = 622,
    N_E5  = 659,
    N_F5  = 698,
    N_FS5 = 740,
    N_G5  = 784,
    N_GS5 = 831,
    N_A5  = 880,
    N_AS5 = 932,
    N_B5  = 988,

    // Початок третьої октави
    NOTE_C6  = 1047
} NoteFreqHz;