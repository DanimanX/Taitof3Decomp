/* ROM 0x1473FA: step the 18-entry (0x20-byte) particle table at A4+0x44.
 * For every live entry it advances the position by the per-entry velocity
 * (A3+4 / A3+8, pre-biased by 0x2000/0x6000), projects both endpoints through
 * the A4 viewpoint (A4+4..A4+0x10) scaled by the A4+0x14 field of view, takes
 * the screen deltas with a strength from A3+0xC/A3+0x10, rounds and swaps to
 * pixel coordinates, and -- while the A5+0x1CF0 countdown for the A3+0x18
 * layer slot is positive -- pushes a 9-word sprite record onto the list whose
 * head lives at A5+0x1D00 + layer*4. The entry dies when its A3+0x14 life
 * countdown reaches 0:
 *
 *   1473FA  a3 = a4+0x44 ; d7 = 0x11f (0x120 entries)
 *   147402  skip if long(a3) == 0 ; project A3+4/A3+8 twice through the view
 *   14746A  swap to pixels ; d4 = -(w(a4+0x14)-0x80) (low word)
 *   147474  layer = w(a3+0x18) & 7 ; if w(a5+0x1cf0+layer*2) != 0 push record
 *   1474AC  position -= (0x2000,0x6000) ; if --w(a3+0x14) <= 0 kill entry
 *   1474C6  a3 += 0x20 ; dbra d7
 */
#include "ea_auto.h"

/* MULS.L Dn,Dm: 32x32 signed multiply, 32-bit (low) result */
static uint32_t muls32(uint32_t a, uint32_t b)
{
    return (uint32_t)((int64_t)(int32_t)a * (int64_t)(int32_t)b);
}

/* ASR.L #n on a 32-bit value */
static uint32_t asr32(uint32_t v, unsigned n)
{
    return (uint32_t)((int32_t)v >> n);
}

int Ea_1473FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a3;

    a3 = a4 + 0x44u;                                   /* 0x1473FA lea */
    d7 = (d7 & 0xFFFF0000u) | 0x011Fu;                 /* 0x1473FE move.w #$11f */

    for (;;) {
        d6 = rd32(m, a3);                              /* 0x147402 move.l (a3),d6 */
        if (d6 == 0u)                                  /* 0x147404 beq */
            goto next;

        /* 0x147408..0x14741C */
        d0 = rd32(m, a3 + 0x04u);
        d1 = rd32(m, a3 + 0x08u);
        d0 += rd32(m, a4 + 0x22u);
        d1 += rd32(m, a4 + 0x26u);
        d2 = d0;
        d3 = d1;
        d4 = (d4 & 0xFFFF0000u) | rd16(m, a4 + 0x14u);

        /* 0x147420..0x147432: world-relative deltas scaled by the view word */
        d0 -= rd32(m, a4 + 0x04u);
        d1 -= rd32(m, a4 + 0x08u);
        d2 -= rd32(m, a4 + 0x0Cu);
        d3 -= rd32(m, a4 + 0x10u);
        d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)d4;  /* 0x147430 ext.l d4 */
        d2 = muls32(d4, d2);                            /* 0x147432 */
        d3 = muls32(d4, d3);                            /* 0x147436 */
        d2 = asr32(d2, 7u);                             /* 0x14743A asr.l #7 */
        d3 = asr32(d3, 7u);                             /* 0x14743C */
        d0 += d2;                                       /* 0x14743E */
        d1 += d3;                                       /* 0x147440 */

        /* 0x147442..0x14745C: plus the per-entry strength offset */
        d2 = rd32(m, a3 + 0x0Cu);
        d3 = rd32(m, a3 + 0x10u);
        d0 += d2;
        d1 += d3;
        d2 = muls32(d4, d2);                            /* 0x14744E */
        d3 = muls32(d4, d3);                            /* 0x147452 */
        d2 = asr32(d2, 7u);                             /* 0x147456 */
        d3 = asr32(d3, 7u);                             /* 0x147458 */
        d0 += d2;                                       /* 0x14745A */
        d1 += d3;                                       /* 0x14745C */

        /* 0x14745E..0x147472: round, swap to pixels, mirror the strength */
        d0 += 0x8000u;                                  /* 0x14745E */
        d1 += 0x8000u;                                  /* 0x147464 */
        d0 = (d0 << 16) | (d0 >> 16);                   /* 0x14746A swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                   /* 0x14746C swap d1 */
        d4 = (d4 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d4 - 0x80u);          /* 0x14746E subi.w */
        d4 = (d4 & 0xFFFF0000u) |
             (uint16_t)(0u - (uint16_t)d4);             /* 0x147472 neg.w */

        /* 0x147474 layer slot ; 0x147484 tst.w ; 0x147486 beq */
        d2 = rd16(m, a3 + 0x18u) & 7u;                  /* 0x147474 andi.w #$7 */
        a0 = a5 + 0x1CF0u + (uint32_t)(int16_t)(uint16_t)d2 * 2u;
        if (rd16(m, a0) != 0u) {
            wr16(m, a0, (uint16_t)(rd16(m, a0) - 1u));  /* 0x147488 subq.w */

            /* 0x14748A lea $1d00(a5),a0 ; 0x14748E lea (a0,d2.w*4),a0 */
            a0 = a5 + 0x1D00u + (uint32_t)(int16_t)(uint16_t)d2 * 4u;
            d2 = a0;                                    /* 0x147492 move.l a0,d2 */
            a0 = rd32(m, a0);                           /* 0x147494 movea.l (a0),a0 */

            a0 -= 2u;                                   /* 0x147496 clr.w -(a0) */
            wr16(m, a0, 0u);
            a0 -= 2u;                                   /* 0x147498 clr.w -(a0) */
            wr16(m, a0, 0u);
            a0 -= 2u;                                   /* 0x14749A w[a3+0x1c] */
            wr16(m, a0, rd16(m, a3 + 0x1Cu));
            a0 -= 2u;                                   /* 0x14749E move.w d1 */
            wr16(m, a0, (uint16_t)d1);
            a0 -= 2u;                                   /* 0x1474A0 move.w d0 */
            wr16(m, a0, (uint16_t)d0);
            a0 -= 2u;                                   /* 0x1474A2 move.w d4 */
            wr16(m, a0, (uint16_t)d4);
            a0 -= 2u;                                   /* 0x1474A4 move.w d4 */
            wr16(m, a0, (uint16_t)d4);
            a0 -= 4u;                                   /* 0x1474A6 move.l d6 */
            wr32(m, a0, d6);
            wr32(m, d2, a0);                            /* 0x1474A8 move.l a0,(d2) */
        }

        /* 0x1474AC..0x1474C4: advance the entry, retire it on life 0 */
        wr32(m, a3 + 0x04u, rd32(m, a3 + 0x04u) - 0x2000u);
        wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) - 0x6000u);
        {
            uint16_t life = (uint16_t)(rd16(m, a3 + 0x14u) - 1u);

            wr16(m, a3 + 0x14u, life);                  /* 0x1474BC subq.w */
            if ((int16_t)life <= 0)                     /* 0x1474C0 bgt */
                wr32(m, a3, 0u);                        /* 0x1474C4 clr.l */
        }

next:
        a3 += 0x20u;                                    /* 0x1474C6 lea $20(a3),a3 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)                    /* 0x1474CA dbra d7 */
            break;
    }

    r->d[0] = d0;                                       /* 0x1474CE rts */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
