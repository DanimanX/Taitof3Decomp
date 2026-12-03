/* ROM 0x00DCF0: dispatch the player HUD's animation substate. */
#include "bb_auto.h"

static uint32_t signed_word(uint32_t value)
{
    return (uint32_t)(int32_t)(int16_t)value;
}

/* ROM 0x00E824: advance the animation and flag a completed loop.
 * The nonzero terminator sets the flag at 0x00E854. */
static void animate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[6];
    uint32_t script = rd32(m, sprite + 0x1Eu);  /* 0x00E824 */

    wr8(m, sprite + 2u, rd8(m, sprite + 2u) & ~0x80u); /* 0x00E828 */
    for (;;) {
        uint16_t timer = (uint16_t)(rd16(m, sprite + 0x24u) - 1u);
        wr16(m, sprite + 0x24u, timer);        /* 0x00E82E */
        if (!(timer & 0x8000u))                /* 0x00E832 */
            break;
        for (;;) {
            uint16_t frame = (uint16_t)(rd16(m, sprite + 0x22u) + 1u);
            uint32_t entry = script + signed_word(frame) * 4u;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | frame; /* 0x00E836-0x00E83A */
            if (rd16(m, entry) != 0u) {       /* 0x00E83C-0x00E840 */
                wr16(m, sprite + 0x22u, frame); /* 0x00E842 */
                wr16(m, sprite + 0x24u, rd16(m, entry + 2u)); /* 0x00E846 */
                break;                        /* 0x00E84C */
            }
            if (rd16(m, entry + 2u) != 0u) {  /* 0x00E84E-0x00E852 */
                wr8(m, sprite + 2u, rd8(m, sprite + 2u) | 0x80u); /* 0x00E854 */
            } else {
                script = entry + 4u;          /* 0x00E85C */
                wr32(m, sprite + 0x1Eu, script); /* 0x00E860 */
            }
            wr16(m, sprite + 0x22u, 0xFFFFu);  /* 0x00E864-0x00E86A */
        }
    }
    r->a[0] = script;
    r->a[7] += 4u;                             /* 0x00E834 */
}

/* ROM 0x00DE8A: select the main HUD sprite tile for the current frame. */
static void update_tile(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[6];
    uint16_t style = (uint16_t)(rd16(m, sprite + 0x2Au) + rd16(m, sprite + 0x2Cu)); /* 0x00DE8A-0x00DE8E */
    uint16_t frame = rd16(m, sprite + 0x22u);  /* 0x00DE9A */
    uint16_t tile;

    r->a[0] = rd32(m, 0x00DEAAu + signed_word(style) * 4u); /* 0x00DE92 */
    r->a[1] = rd32(m, sprite + 0x1Eu);         /* 0x00DE96 */
    tile = rd16(m, r->a[1] + signed_word(frame) * 4u); /* 0x00DE9E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | tile;
    wr16(m, sprite + 4u, rd16(m, r->a[0] + signed_word(tile) * 2u - 2u)); /* 0x00DEA2 */
    r->a[7] += 4u;                             /* 0x00DEA8 */
}

/* ROM 0x00DF02: update the secondary HUD sprite's tile and offsets. */
static void update_secondary_sprite(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[6];
    uint32_t slot = sprite + 0xC0u;            /* 0x00DF02 */
    uint16_t frame = rd16(m, sprite + 0x22u);  /* 0x00DF0A */
    uint16_t index, style, offset;
    uint32_t tile_entry;

    r->a[0] = slot;
    r->a[1] = rd32(m, sprite + 0x1Eu);         /* 0x00DF06 */
    index = (uint16_t)(rd16(m, r->a[1] + signed_word(frame) * 4u) << 1); /* 0x00DF0E-0x00DF12 */
    style = (uint16_t)(rd16(m, sprite + 0x2Au) + rd16(m, sprite + 0x2Cu)); /* 0x00DF14-0x00DF18 */
    index = (uint16_t)(index + ((style >> 1) & 1u)); /* 0x00DF1C-0x00DF20 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | index;
    tile_entry = 0x00DF3Au + signed_word(index) * 8u;
    wr16(m, slot + 4u, rd16(m, tile_entry));    /* 0x00DF22 */
    offset = rd16(m, tile_entry + 2u);         /* 0x00DF28 */
    if (r->d[7] & 1u)                         /* 0x00DF2C-0x00DF30 */
        offset = (uint16_t)-offset;            /* 0x00DF32 */
    wr16(m, slot + 6u, offset + rd16(m, sprite + 0x2Eu)); /* 0x00DF34-0x00DF38 */
    offset = (uint16_t)(rd16(m, tile_entry + 4u) + rd16(m, sprite + 0x32u)); /* 0x00DF3C-0x00DF40 */
    r->d[1] = offset;
    wr16(m, slot + 0xAu, offset);              /* 0x00DF44 */
    r->a[7] += 4u;                             /* 0x00DF48 */
}

int Bb_00DCF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t state = r->a[5] + 0x184u + signed_word(r->d[7]) * 2u;

    r->d[0] = rd8(m, state + 1u);              /* 0x00DCF0-0x00DCF2 */
    if (rd32(m, 0x00DCFEu + r->d[0] * 4u) != 0x00DE6Au) { /* 0x00DCF8 */
        /* 0x00DD06: initialization calls the Line-A palette service. */
        return -1;
    }

    /* ROM 0x00DE6A: advance the overlay or switch to HUD state 4. */
    push_long(m, r, 0x00DE6Eu);                /* 0x00DE6A */
    animate(m, r);
    if (rd8(m, r->a[6] + 2u) & 0x80u) {       /* 0x00DE6E-0x00DE74 */
        wr16(m, state, 0x0400u);               /* 0x00DE80 */
        r->a[7] += 4u;                         /* 0x00DE88 */
        return 0;
    }
    push_long(m, r, 0x00DE7Au);                /* 0x00DE76 */
    update_tile(m, r);
    push_long(m, r, 0x00DE7Eu);                /* 0x00DE7A */
    update_secondary_sprite(m, r);
    r->a[7] += 4u;                             /* 0x00DE7E */
    return 0;
}
