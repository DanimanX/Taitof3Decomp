/* ROM 0x0EE97E: draw one character-RAM row. Bb_0EE84E computes the RAM cursor
 * from (A6+0x14)+A5[-0x78A4] / (A6+0x12)+A5[-0x78A2]; then the bytes at A6+0xC
 * are read until one is 0 or the A5[-0x78A0] counter runs out, each converted
 * to a tile word (byte rotated left 1, shifted into the high byte) and stored
 * into the cursor. The advanced cursor goes back to A5[-0x78A8].
 * Fixed: the movem.l d1/a1,-(a7) frame was saved at SP-4/SP-8 without moving
 * SP, so the bsr return address overwrote D1 (D1 at SP-8, A1 at SP-4). */
#include "bb_auto.h"

#define LO(x) ((uint16_t)(x))

int Bb_0EE97E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d1 = r->d[1], sv_a1 = r->a[1];            /* 0x0EE97E movem.l d1/a1 */
    uint32_t a0, a1, d0, d1;
    uint32_t sa = r->a[5];

    wr32(m, r->a[7] - 8u, sv_d1);                         /* 0x0EE97E movem.l d1/a1,-(a7) */
    wr32(m, r->a[7] - 4u, sv_a1);
    r->a[7] -= 8u;

    d0 = r->d[0]; d1 = r->d[1]; a0 = r->a[0]; a1 = r->a[1];
    d0 = set_word(d0, (uint16_t)rd16(m, r->a[6] + 0x14u)); /* 0x0EE982 move.w $14(a6),d0 */
    d1 = set_word(d1, (uint16_t)rd16(m, r->a[6] + 0x12u)); /* 0x0EE986 move.w $12(a6),d1 */
    d0 = set_word(d0, (uint16_t)(LO(d0) + rd16(m, sa - 0x78A4u))); /* 0x0EE98A add.w */
    d1 = set_word(d1, (uint16_t)(LO(d1) + rd16(m, sa - 0x78A2u))); /* 0x0EE98E add.w */

    r->d[0] = d0; r->d[1] = d1;                            /* the bsr reads D0/D1 */
    push_long(m, r, 0x0EE996u);                            /* 0x0EE992 bsr $ee84e */
    Bb_0EE84E(m, r);
    d0 = r->d[0]; d1 = r->d[1];

    a1 = rd32(m, sa - 0x78A8u);                            /* 0x0EE996 movea.l -$78a8(a5),a1 */
    d0 = set_word(d0, (uint16_t)rd16(m, r->a[6] + 0x10u)); /* 0x0EE99A move.w $10(a6),d0 */
    /* 0x0EE99E rol.b #1,d0 */
    {
        uint8_t b = (uint8_t)((((uint8_t)d0 << 1) | ((uint8_t)d0 >> 7)) & 0xFFu);
        d0 = (d0 & 0xFFFFFF00u) | b;
    }
    d0 = set_word(d0, (uint16_t)(LO(d0) << 8));            /* 0x0EE9A0 lsl.w #$8 */
    d1 = set_word(r->d[1], (uint16_t)rd16(m, sa - 0x78A0u)); /* 0x0EE9A2 move.w -$78a0(a5),d1 */
    d1 = set_word(d1, (uint16_t)(LO(d1) - 1u));            /* 0x0EE9A6 subq.w #1 */
    a0 = rd32(m, r->a[6] + 0x0Cu);                         /* 0x0EE9A8 movea.l $c(a6),a0 */

    for (;;) {                                             /* 0x0EE9AC bra $ee9b0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(uint8_t)rd8(m, a0); /* 0x0EE9B0 move.b (a0)+,d0 */
        a0 += 1u;
        if ((d0 & 0xFFu) == 0u)                            /* 0x0EE9B2 dbeq: EQ, no decrement */
            break;
        d1 = set_word(d1, (uint16_t)(LO(d1) - 1u));        /* dbeq: decrement, branch if != -1 */
        if (LO(d1) == 0xFFFFu)
            break;
        wr16(m, a1, (uint16_t)LO(d0));                     /* 0x0EE9AE move.w d0,(a1)+ */
        a1 += 2u;
    }

    wr32(m, sa - 0x78A8u, a1);                             /* 0x0EE9B6 move.l a1,-$78a8(a5) */

    r->d[0] = d0;
    r->d[1] = rd32(m, r->a[7] + 0u);                      /* 0x0EE9BA movem.l (a7)+,d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x0EE9BE rts */
    return 0;
}
