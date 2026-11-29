/* ROM 0x0CBAD0: level event 0x978. The first time the map coordinate
 * w[A5+0x1BAC] reaches 0x978 it latches b[A5+0x1C4A], installs the four tile
 * blocks at A5+0x984..0x994 with their view window (0x160/0x80/0x8C/0x210),
 * arms the two 0xB4 timers and the 0x3C one, marks b[A5+0x1C2C], takes one of
 * the 16 slots at A5+0x1B1C, and asks 0x0BE034 twice for two 0x80-byte objects
 * in the 0x41B920 pool, re-arming each with the 0x0CBBA4 step and count 1.
 * Afterwards, while b[A5+0x1C4B] holds, the low bits of the long at A5-0x6108
 * bump w[A5+0x1C4C]. */
#include "ea_auto.h"

/* ROM 0x0C76EA: claim the next free word of the A5+0x1B1C ring: probe 16 words
 * from A5+0x1CAC with step 4 and mask 0x3C. D0/D1/A1 are saved. On success
 * A5+0x1CAC = probe, A5+0x1CAE += 1, a0 = the slot and the slot pointer goes to
 * A5+0x1ADC+4*counter; the `move.l a0,(a1,d0.w*4)` ending that path clears Z,
 * which is what the caller's beq tests (not D0). Returns 1 on success. */
static int sub_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t base = a5 + 0x1B1Cu;                    /* 0x0C76F0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);             /* 0x0C76F4 */
    int probe;

    for (probe = 0; probe <= 0x0F; probe++) {        /* 0x0C76EE moveq #$f,d0 */
        d1 = (uint16_t)(d1 + 4u);                    /* 0x0C76F8 */
        d1 = (uint16_t)(d1 & 0x003Cu);               /* 0x0C76FA */
        if (rd16(m, base + (uint32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
    }
    if (probe > 0x0F) {                              /* 0x0C7704 / 0x0C770C */
        r->d[0] = 0u;
        r->a[0] = base;
        return 0;
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    base = base + (uint32_t)(int16_t)d1;             /* 0x0C7714 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    wr32(m, a5 + 0x1ADCu
         + (uint32_t)((int16_t)(uint16_t)rd16(m, a5 + 0x1CAEu) * 4), base); /* 0x0C7724 */
    r->a[0] = base;
    return 1;
}

/* ROM 0x0BE034: find a free 0x80-byte object in the 64-entry pool at 0x41B920
 * (ring start at 0x41B81A, a long <= 0 means free), claim it, log it at
 * 0x41B81C[++0x41B818], clear its +0x24 and return it through the caller's
 * reserved long at SP+4 (the ROM writes $18(A7)). D0-D2/A0-A1 are saved.
 * Returns the object pointer, 0 when the pool is full. */
static uint32_t sub_BE034(const f3mem_t *m)
{
    uint32_t a0 = 0x0041B920u;                       /* 0x0BE038 lea.l */
    uint16_t d0 = rd16(m, 0x0041B81Au);              /* 0x0BE03E */
    uint16_t d2 = 0u;
    int probe;

    for (probe = 0; probe <= 0x3F; probe++) {        /* 0x0BE044 moveq #$3f,d1 */
        d0 = (uint16_t)((d0 + 1u) & 0x3Fu);          /* 0x0BE046..0x0BE048 */
        d2 = (uint16_t)(d0 << 7);                    /* 0x0BE04C/0x0BE04E lsl.w #7 */
        if ((int32_t)rd32(m, a0 + (uint32_t)(int16_t)d2) <= 0) /* 0x0BE050 ble */
            break;
    }
    if (probe > 0x3F)
        return 0u;                                   /* 0x0BE05A clr.l $18(a7) */

    a0 += (uint32_t)(int16_t)d2;                     /* 0x0BE064 adda.w d2,a0 */
    wr16(m, 0x0041B81Au, d0);                        /* 0x0BE066 */
    wr16(m, 0x0041B818u, (uint16_t)(rd16(m, 0x0041B818u) + 1u)); /* 0x0BE06C */
    wr32(m, a0 + 0x24u, 0u);                         /* 0x0BE07E clr.l $24(a0) */
    wr32(m, 0x0041B81Cu
         + (uint32_t)((int16_t)(uint16_t)rd16(m, 0x0041B818u) * 4), a0); /* 0x0BE082 */
    return a0;
}

int Ea_0CBAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t p;

    /* 0x0CBAD0 cmpi.w #$978,$1bac(a5) ; blt.w $cbb90
     * 0x0CBADA tst.b $1c4a(a5) ; bne.w $cbb90 */
    if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0978
        && rd8(m, a5 + 0x1C4Au) == 0u) {
        wr8(m, a5 + 0x1C4Au, 0xFFu);                 /* 0x0CBAE2 st.b */

        /* 0x0CBAE6..0x0CBB1E: tile blocks + view window */
        wr32(m, a5 + 0x0984u, 0x00129CFCu);
        wr32(m, a5 + 0x0988u, 0x00129E48u);
        wr32(m, a5 + 0x098Cu, 0x00129FB6u);
        wr32(m, a5 + 0x0990u, 0x0012A424u);
        wr16(m, a5 + 0x0998u, 0x0160u);
        wr16(m, a5 + 0x099Au, 0x0080u);
        wr16(m, a5 + 0x099Cu, 0x008Cu);
        wr16(m, a5 + 0x099Eu, 0x0210u);
        wr32(m, a5 + 0x0994u, 0x0012B7B4u);

        /* 0x0CBB26..0x0CBB38: timers + flag */
        wr16(m, a5 + 0x1C5Au, 0x00B4u);
        wr16(m, a5 + 0x1C82u, 0x00B4u);
        wr16(m, a5 + 0x1C5Cu, 0x003Cu);
        wr8(m, a5 + 0x1C2Cu, 0xFFu);

        /* 0x0CBB3C bsr.w $c76ea ; 0x0CBB40 beq.b $cbb4c */
        if (sub_C76EA(m, r)) {
            wr16(m, r->a[0] + 2u, 0x009Fu);          /* 0x0CBB42 */
            wr16(m, r->a[0], 0x006Cu);               /* 0x0CBB48 */
        }

        /* 0x0CBB4C subq.w #4,a7 ; jsr $be034 ; 0x0CBB54 move.l (a7)+,$1c70(a5) */
        p = sub_BE034(m);
        wr32(m, a5 + 0x1C70u, p);
        if (p != 0u) {                               /* 0x0CBB58 beq.b $cbb6e */
            wr32(m, p, 0x000CBBA4u);                 /* 0x0CBB5A ([$1c70,a5]) */
            wr16(m, p + 0x7Eu, 1u);                  /* 0x0CBB64 ([$1c70,a5],$7e) */
        }

        /* 0x0CBB6E..0x0CBB86: the same for A5+0x1C74 */
        p = sub_BE034(m);
        wr32(m, a5 + 0x1C74u, p);
        if (p != 0u) {                               /* 0x0CBB7A beq.b $cbb90 */
            wr32(m, p, 0x000CBBA4u);                 /* 0x0CBB7C */
            wr16(m, p + 0x7Eu, 1u);                  /* 0x0CBB86 */
        }
    }

    /* 0x0CBB90 tst.b $1c4b(a5) ; beq.b $cbba4 */
    if (rd8(m, a5 + 0x1C4Bu) != 0u) {
        /* 0x0CBB96 move.l -$6108(a5),d0 ; 0x0CBB9A andi.w #$3,d0 ; beq */
        uint32_t d0 = rd32(m, a5 - 0x6108u);

        r->d[0] = (d0 & 0xFFFF0000u) | (d0 & 0x0003u);
        if ((d0 & 0x0003u) != 0u)                    /* 0x0CBBA0 addq.w #$1 */
            wr16(m, a5 + 0x1C4Cu, (uint16_t)(rd16(m, a5 + 0x1C4Cu) + 1u));
    }

    r->a[7] = sp + 4u;                               /* 0x0CBBA4 rts */
    return 0;
}
