/* ROM 0x146FEA: per-frame tick of the elevator-car/moving-platform object: it
 * clamps its speed index, steps the movement, and runs six already-decompiled
 * sub-steps:
 *
 *   146FEA  bsr $14700C   ; speed index clamp + speed table
 *   146FEE  bsr $14712E
 *   146FF2  bsr $14719A
 *   146FF6  bsr $1472B2
 *   146FFA  bsr $147332
 *   146FFE  bsr $147398   ; script byte stream + tail
 *   147002  bsr $1473FA
 *   147006  bsr $1476B4
 *   14700A  rts
 *
 * 0x14700C and 0x147398 are inlined below as static helpers. */
#include "ea_auto.h"

/* 0x14700C: clamp the word at $14(a4) to $80 (unsigned) and set $18(a4) from
 * the $14702C word table indexed by it (scale 2). */
static void sub_14700C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v = rd16(m, a4 + 0x14u);                /* 0x14700C cmpi.w #$80,$14(a4) */

    if (v > 0x0080u) {                               /* 0x147012 bls */
        v = 0x0080u;                                 /* 0x147016 move.w #$80,$14(a4) */
        wr16(m, a4 + 0x14u, v);
    }
    r->d[0] = set_word(r->d[0], v);                  /* 0x14701C move.w $14(a4),d0 */
    wr16(m, a4 + 0x18u,                              /* 0x147020 move.w $14702c(pc,d0.w),$18(a4) */
         rd16(m, 0x14702Cu + (uint32_t)v * 2u));
    r->a[7] += 4u;                                   /* 0x14702A rts */
}

/* 0x147398: advance the object's script pointer at $30(a4) one byte at a time;
 * each non-zero byte is fed to 0x147620 (already translated) with the fixed
 * colour bases $7E0000 / $1380000, then the tail 0x1479B2 runs. */
static void sub_147398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint8_t b;

    if (rd32(m, a4 + 0x30u) != 0u) {                 /* 0x147398 tst.l $30(a4) / beq */
        wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) + 0x600u);  /* 0x1473A0 addi.l #$600 */
        if ((int16_t)rd16(m, a4 + 0x2Cu) > 0) {      /* 0x1473A8 tst.w / ble */
            wr16(m, a4 + 0x2Cu, (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u)); /* 0x1473B0 */
            a0 = rd32(m, a4 + 0x30u);                /* 0x1473B4 movea.l $30(a4),a0 */
            r->d[0] = 0x007E0000u;                   /* 0x1473B8 move.l #$7e0000,d0 */
            r->d[1] = 0x01380000u;                   /* 0x1473BE move.l #$1380000,d1 */
            for (;;) {
                b = rd8(m, a0);                      /* 0x1473C4 clr.w d2 / move.b (a0)+,d2 */
                a0 += 1u;
                r->d[2] = set_word(r->d[2], (uint16_t)b);
                if (b == 0u) {                       /* 0x1473C8 beq */
                    break;
                }
                push_long(m, r, 0x1473D0u);          /* 0x1473CC bsr $147620 */
                Ea_147620(m, r);
            }
            wr32(m, a4 + 0x30u, a0);                 /* 0x1473D2 move.l a0,$30(a4) */
            if (rd8(m, a0) == 0u) {                  /* 0x1473D6 tst.b (a0) / bne */
                wr32(m, a4 + 0x30u, 0u);             /* 0x1473DC clr.l $30(a4) */
            }
        }
    }
    push_long(m, r, 0x1473E4u);                      /* 0x1473E0 bsr $1479B2 */
    Ea_1479B2(m, r);
    r->a[7] += 4u;                                   /* 0x1473E4 rts */
}

int Ea_146FEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x146FEEu);                      /* 0x146FEA bsr $14700C */
    sub_14700C(m, r);
    push_long(m, r, 0x146FF2u);                      /* 0x146FEE bsr $14712E */
    Ea_14712E(m, r);
    push_long(m, r, 0x146FF6u);                      /* 0x146FF2 bsr $14719A */
    Ea_14719A(m, r);
    push_long(m, r, 0x146FFAu);                      /* 0x146FF6 bsr $1472B2 */
    Ea_1472B2(m, r);
    push_long(m, r, 0x146FFEu);                      /* 0x146FFA bsr $147332 */
    Ea_147332(m, r);
    push_long(m, r, 0x147002u);                      /* 0x146FFE bsr $147398 */
    sub_147398(m, r);
    push_long(m, r, 0x147006u);                      /* 0x147002 bsr $1473FA */
    Ea_1473FA(m, r);
    push_long(m, r, 0x14700Au);                      /* 0x147006 bsr $1476B4 */
    Ea_1476B4(m, r);

    r->a[7] = sp + 4u;                               /* 0x14700A rts */
    return 0;
}
