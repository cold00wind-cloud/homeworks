#include <stdbool.h>
#include <buzzer.h>
#include <config.h>
#include "player.h"

void player_update(Player *pl, uint32_t now)
{
    uint32_t elapsed = now - pl->started_at;

    switch (pl->phase)
    {
    case PH_NOTE:
        if (elapsed >= pl->song[pl->index].dur)
        {
            buzzer_off(pl->bz);
            pl->phase = PH_GAP;
            pl->started_at = now;
            return;
        }
        break;
    case PH_GAP:
        if (elapsed >= 50)
        {
            pl->phase = PH_START;
            pl->index = pl->index < pl->count-1 ? pl->index + 1 : 0;
            pl->started_at = now;
            return;
        }
        break;

    case PH_START:
        buzzer_tone(pl->bz, pl->song[pl->index].freq);
        pl->phase = PH_NOTE;
        break;

    default:
        break;
    }
}