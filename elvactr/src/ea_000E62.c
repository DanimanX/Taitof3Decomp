/* ROM 0x000E62: build a palette ramp — claim a free 6-byte slot in the
 * 32-entry table at 0x416180 and hand the two colour arrays (A0 = samples,
 * A1 = 0x000EE0, the target colours), the start colour D0.w, the shift in
 * D1.w and the run count D2.w to 0x000D54, which expands the intermediate
 * records at 0x410000. Frame: link A6 (args at A6+8 .. A6+0x14). Returns
 * D0 = slot pointer, or -1 when every slot is taken / the count was zero. */
#include "ea_auto.h"

/* lsl.w: word shift, count is the low 6 bits; 16..63 shifts out every bit. */
static uint16_t lsl_word(uint32_t count, uint16_t v)
{
    unsigned n = (unsigned)(count & 63u);

    if (n >= 16u)
        return 0u;
    return (uint16_t)(v << n);
}

/* 0x000D54: find a free slot in the 32 x 6-byte table at 0x416180 (slot word 0
 * = free, stride 6; the destination record base is slot*0x300 at 0x410000),
 * stamp it with D2.w / 1<<D1.w / D0.w and expand the ramp through 0x000D9C.
 * Returns A0 = slot address, or -1. Saves and restores D0-D7/A1-A3. */
static void s_000d54(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];                    /* return address at SP */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = 0u, d7 = 0x1Fu;
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = 0x00416180u;

    /* 0x000D54 ori.w #$700,sr ... 0x000D96 andi.w #$f0ff,sr: net clears the
     * interrupt mask bits 8-11 (SR is not otherwise touched). */
    r->sr &= 0xF0FFu;

    /* 0x000D58 movem.l d0-d7/a1-a3,-(a7): 44 bytes, D0 at the lowest address */
    r->a[7] = sp - 44u;
    wr32(m, sp - 44u, d0);
    wr32(m, sp - 40u, d1);
    wr32(m, sp - 36u, d2);
    wr32(m, sp - 32u, d3);
    wr32(m, sp - 28u, d4);
    wr32(m, sp - 24u, d5);
    wr32(m, sp - 20u, r->d[6]);                     /* the entry D6/D7/A3, not the loop's */
    wr32(m, sp - 16u, r->d[7]);
    wr32(m, sp - 12u, a1);
    wr32(m, sp - 8u, a2);
    wr32(m, sp - 4u, r->a[3]);

    for (;;) {
        if (rd16(m, a3) != 0u) {                    /* 0x000D66 tst.w (a3) / bne */
            d6 += 0x300u;                           /* 0x000D82 addi.w #$300,d6 */
            a3 += 6u;                               /* 0x000D86 lea 6(a3),a3 */
            d7 = (d7 - 1u) & 0xFFFFu;               /* 0x000D8A dbra */
            if ((int16_t)(uint16_t)d7 != -1)
                continue;
            a0 = 0xFFFFFFFFu;                       /* 0x000D8E/0x000D90 suba/subq */
            break;
        }

        wr16(m, a3, (uint16_t)d2);                  /* 0x000D6A move.w d2,(a3) */
        if ((uint16_t)d2 == 0u) {                   /* 0x000D6C beq */
            a0 = 0xFFFFFFFFu;                       /* 0x000D8E/0x000D90 */
            break;
        }
        d5 = set_word(d5, lsl_word(d1, 1u));        /* 0x000D6E/0x000D70 */
        wr16(m, a3 + 2u, (uint16_t)d5);             /* 0x000D72 */
        wr16(m, a3 + 4u, (uint16_t)d0);             /* 0x000D76 */

        /* 0x000D7A jsr 0x000D9C */
        push_long(m, r, 0x000D7Eu);
        r->a[0] = a0;
        r->a[1] = a1;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[6] = d6;
        Ea_000D9C(m, r);

        a0 = a3;                                    /* 0x000D7E movea.l a3,a0 */
        break;
    }

    r->a[7] = sp;                                   /* 0x000D92 movem.l (a7)+ */
    r->d[0] = rd32(m, sp - 44u);
    r->d[1] = rd32(m, sp - 40u);
    r->d[2] = rd32(m, sp - 36u);
    r->d[3] = rd32(m, sp - 32u);
    r->d[4] = rd32(m, sp - 28u);
    r->d[5] = rd32(m, sp - 24u);
    r->d[6] = rd32(m, sp - 20u);
    r->d[7] = rd32(m, sp - 16u);
    r->a[1] = rd32(m, sp - 12u);
    r->a[2] = rd32(m, sp - 8u);
    r->a[3] = rd32(m, sp - 4u);
    r->a[0] = a0;                                   /* not saved by the movem */
    r->a[7] = sp + 4u;                              /* 0x000D9A rts */
}

int Ea_000E62(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a6 = sp - 4u;                    /* 0x000E62 link.w a6,#0 */
    uint32_t d0, d1, d2;

    wr32(m, sp - 4u, r->a[6]);                      /* 0x000E62 link */

    /* 0x000E66 movem.l d1-d2/a0-a1,-(a7): 16 bytes at SP-20..SP-4 */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u, r->d[1]);
    wr32(m, sp - 16u, r->d[2]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);

    /* 0x000E6A..0x000E76 load the four stack arguments */
    r->a[0] = rd32(m, a6 + 8u);
    d0 = rd32(m, a6 + 0x0Cu);
    d1 = rd32(m, a6 + 0x10u);
    d2 = rd32(m, a6 + 0x14u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = 0x00000EE0u;                          /* 0x000E7A lea.l $ee0(pc),a1 */

    /* 0x000E7E jsr $d54.w */
    push_long(m, r, 0x000E82u);
    s_000d54(m, r);

    r->d[0] = r->a[0];                              /* 0x000E82 move.l a0,d0 */
    r->d[1] = rd32(m, sp - 20u);                    /* 0x000E84 movem.l (a7)+ */
    r->d[2] = rd32(m, sp - 16u);
    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[6] = rd32(m, sp - 4u);                     /* 0x000E88 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x000E8A rts */
    return 0;
}
