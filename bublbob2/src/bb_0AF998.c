/* ROM 0x0AF998: dispatch the current round's text-plane transition.
 * Round 2: 0x01B416 now writes its movem.l d0/a0 frame (SP-8) and pops it. */
#include "bb_auto.h"

/* ROM 0x01B416: clear the 8 KiB text plane, preserving D0 and A0. */
static void clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fr = r->a[7] - 8u;                    /* 0x01B416 movem.l d0/a0,-(a7) */

    r->a[7] = fr;
    wr32(m, fr + 0u, r->d[0]);
    wr32(m, fr + 4u, r->a[0]);
    for (uint32_t addr = 0x616000u; addr < 0x618000u; addr += 4u)
        wr32(m, addr, 0u);                          /* 0x01B41A-0x01B42A */
    r->d[0] = rd32(m, fr + 0u);                    /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, fr + 4u);
    r->a[7] = fr + 12u;                            /* pop + 0x01B432 rts */
}

/* 0x0AFB0E: clear the overlay and draw the round-specific text block. */
static void draw_round_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x6D68u, 0u);                     /* 0x0AFB0E */
    push_long(m, r, 0x0AFB18u);                    /* 0x0AFB12 */
    clear_text_plane(m, r);
    wr32(m, a5 - 0x7D78u, 0u);                     /* 0x0AFB18 */
    wr32(m, a5 - 0x7D64u, 0u);                     /* 0x0AFB1C */
    push_long(m, r, 0x0843EAu);                    /* 0x0AFB20 */
    r->a[7] -= 2u;                                 /* 0x0AFB26 */
    wr16(m, r->a[7], 0x78u);
    push_long(m, r, 0x617100u);                    /* 0x0AFB2A */
    push_long(m, r, 0x0AFB36u);                    /* 0x0AFB30 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                                /* 0x0AFB36 */
    r->a[7] += 4u;                                 /* 0x0AFB3A */
}

/* 0x0AFB3C: clear the overlay and set its second longword to 0xFF000000. */
static void reset_overlay(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0AFB42u);                    /* 0x0AFB3C */
    clear_text_plane(m, r);
    wr32(m, r->a[5] - 0x7D78u, 0u);                /* 0x0AFB42 */
    wr32(m, r->a[5] - 0x7D64u, 0xFF000000u);       /* 0x0AFB46 */
    r->a[7] += 4u;                                 /* 0x0AFB4E */
}

int Bb_0AF998(const f3mem_t *m, f3regs_t *r)
{
    uint16_t round = rd16(m, r->a[5] + 0x6A50u);   /* 0x0AF998 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | round;
    if (round != 0u) {                            /* 0x0AF99C */
        uint16_t entry = rd16(m, 0x0AAA66u + (int16_t)round * 8); /* 0x0AF99E */
        uint16_t index = (uint16_t)(entry - 8u);   /* 0x0AF9A4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | index;
        switch (rd32(m, 0x0AF9AEu + (int16_t)index * 4)) { /* 0x0AF9A6 */
        case 0x0AFB0Eu:
            draw_round_text(m, r);
            return 0;
        case 0x0AFB3Cu:
            reset_overlay(m, r);
            return 0;
        case 0x0AF9ACu:
            break;
        default:
            return -1;
        }
    }
    r->a[7] += 4u;                                 /* 0x0AF9AC */
    return 0;
}
