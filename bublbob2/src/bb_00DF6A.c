/* ROM 0x00DF6A: dispatch initialization and updates of the character-select HUD. */
#include "bb_auto.h"

static uint32_t signed_word(uint32_t value)
{
    return (uint32_t)(int32_t)(int16_t)value;
}

static int character_taken(const f3mem_t *m, uint32_t a5, uint16_t character)
{
    return (rd8(m, a5 - 0x3280u) == 2u && rd16(m, a5 - 0x364Au) == character) ||
           (rd8(m, a5 - 0x327Fu) == 2u && rd16(m, a5 - 0x35CAu) == character);
}

/* ROM 0x00E246: update the countdown digit from the remaining frames. */
static void update_countdown(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frames = rd16(m, r->a[6] + 0x36u); /* 0x00E246 */
    if (frames & 0x8000u)                      /* 0x00E24A-0x00E24C */
        frames = 0u;

    uint32_t seconds = frames / 60u;           /* 0x00E24E */
    r->d[1] = ((frames % 60u) << 16) | seconds;
    wr16(m, r->a[6] + 0xC4u, rd16(m, 0x00E25Au + seconds * 2u)); /* 0x00E252 */
    r->a[7] += 4u;                             /* 0x00E258 */
}

/* ROM 0x00E0C4: update the current character, cursor, and countdown. */
static int update_selection(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sprite = r->a[6];
    uint16_t frames = (uint16_t)(rd16(m, sprite + 0x36u) - 1u);
    uint32_t input;
    uint16_t character;
    int direction;

    r->d[1] = 0u;                             /* 0x00E0C4 */
    wr16(m, sprite + 0x36u, frames);           /* 0x00E0C6 */
    if (frames & 0x8000u)                     /* 0x00E0CA */
        return -1;                            /* 0x00E154: needs player initialization at 0x017876 */

    input = rd32(m, 0x00E1B8u + signed_word(r->d[7]) * 4u); /* 0x00E0CE */
    r->a[0] = input;
    r->d[1] = (rd8(m, input + 1u) >> 2) & 3u; /* 0x00E0D4 */
    wr16(m, sprite + 0x84u, rd16(m, 0x00E1C0u + r->d[1] * 2u)); /* 0x00E0D8 */
    r->d[1] = (rd8(m, input + 2u) & 8u) ? 0xFFu : 0u; /* 0x00E0E0-0x00E0E6 */
    direction = ((r->d[1] != 0u) ? 1 : 0) - ((rd8(m, input + 2u) & 4u) ? 1 : 0); /* 0x00E0E8-0x00E0F2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)direction;
    character = rd16(m, sprite + 0x2Au);      /* 0x00E0F4 */
    if (direction == 0) {                    /* 0x00E0F8 */
        while (character_taken(m, a5, character)) /* 0x00E0FC-0x00E116 */
            character = (uint16_t)((character + 1u) & 3u); /* 0x00E118-0x00E11E */
    } else {
        do {
            character = (uint16_t)((character + direction) & 3); /* 0x00E120-0x00E12A */
        } while (character_taken(m, a5, character)); /* 0x00E12E-0x00E148 */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | character;
    wr16(m, sprite + 0x2Au, character);        /* 0x00E14A */
    if (rd8(m, input) & 0x10u)                /* 0x00E14E-0x00E152 */
        return -1;                            /* 0x00E154: needs player initialization at 0x017876 */

    push_long(m, r, 0x00E188u);                /* 0x00E184 */
    if (Bb_00E1CE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00E18Cu);                /* 0x00E188 */
    update_countdown(m, r);
    r->a[7] += 4u;                             /* 0x00E18C */
    return 0;
}

int Bb_00DF6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t substate = r->a[5] + 0x185u + signed_word(r->d[7]) * 2u;

    r->d[0] = rd8(m, substate);                /* 0x00DF6A-0x00DF6C */
    switch (rd32(m, 0x00DF78u + r->d[0] * 4u)) { /* 0x00DF72 */
    case 0x00DF80u:
        return Bb_00DF80(m, r);
    case 0x00E0C4u:
        return update_selection(m, r);
    default:
        return -1;
    }
}
