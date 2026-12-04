#pragma once
#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <buzzer.h>
#include <config.h>
#include <notes.h>

typedef struct { NoteFreqHz freq; NoteDuration dur; } Note;

typedef enum { PH_NOTE = 0, PH_GAP, PH_START } Phase;

typedef struct
{
    Buzzer *bz;
    const Note *song;
    size_t count;
    size_t index;
    Phase phase;
    uint32_t started_at;
} Player;


void player_update(Player *pl, uint32_t now);