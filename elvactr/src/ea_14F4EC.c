/* ROM 0x14F4EC: decide whether the point (word at 4(SP), word at 6(SP)) is
 * inside the object's collision box and, if so, return how far the +0xA0
 * field is from the probe:
 *
 *   14F4EC  A1 = long at 8(SP) (the object); D2 = A1+0xA4 + 0x2A
 *   14F504  probe 0x0BD8CE at (4(SP),6(SP)); D2 < key -> not inside
 *   14F518  probe 0x0BD9F2; D2 > key -> not inside
 *   14F524  D0 = A1+0xA0 + 8 - 4(SP), or 1 when that is zero; the word pair at
 *           0xC(SP) is the accepted range of that distance (cmp2), outside it
 *           the routine returns 0. D1/D2/A1 are restored by the movem. */
#include "ea_auto.h"

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t s_asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~v) >> n);
}

/* Word operand sign-extended to a 32-bit delta. */
static uint32_t s_sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: C set when the value is outside the word bounds {lo,hi}
 * at ea and ea+2 (reversed range when lo > hi, bounds themselves inside). */
static int s_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* ROM 0x0BD9F2: probe the map/object world at (D0.w,D1.w). Index the strip
 * table at A5+0x988 with ((D0 - A5+0x998) asr 2) after the row limit check
 * ((D1 - A5+0x99A) asr 1) against A5+0x99E, walk that strip's row list for the
 * first bucket with a top word <= D1, then scan the D3+1 object pointers at
 * 0x41B81C and keep the last box containing the probe. D0.w receives the hit
 * key, A0 its record; off the map D0.w = 0x7FFF and A0 = 0x0BD5AE.
 * (The accepted 0x0BD9F2 draft has the off-map word as 0x8000; the ROM at
 * 0x0BD9BC is move.w #$7fff, which this copy follows.) D2-D4/A1/A2 restore. */
static void s_BD9F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;
    uint32_t fp = sp - 20u;
    int32_t idx;
    uint16_t w;

    /* 0x0BD9F2 movem.l d2-d4/a1-a2,-(a7) */
    r->a[7] = fp;
    wr32(m, fp + 0u, d2);
    wr32(m, fp + 4u, d3);
    wr32(m, fp + 8u, d4);
    wr32(m, fp + 12u, a1);
    wr32(m, fp + 16u, r->a[2]);

    d3 = 0xFFu;                                        /* 0x0BD9F6 moveq #$ff,d3 */
    d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);          /* 0x0BD9F8 move.w d0,d2 */

    /* 0x0BD9FA..0x0BDA06: row = (D1 - A5+0x99A) asr 1, rejected if >= A5+0x99E */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x099Au));
    d4 = (d4 & 0xFFFF0000u) | s_asr_w((uint16_t)d4, 1u);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))
        goto oob;

    /* 0x0BDA08..0x0BDA14: col = (D0 - A5+0x998) asr 2, rejected if >= A5+0x99C */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x0998u));
    d4 = (d4 & 0xFFFF0000u) | s_asr_w((uint16_t)d4, 2u);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))
        goto oob;

    a0 = rd32(m, a5 + 0x0988u);                        /* 0x0BDA16 movea.l $988(a5),a0 */

    /* 0x0BDA1A..0x0BDA2E: first row entry whose top word is <= D1 */
    idx = (int16_t)(uint16_t)d4;
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - rd16(m, a0 + (uint32_t)idx * 2u));
    idx = (int16_t)(uint16_t)d4;
    a0 += s_sx16(rd16(m, a0 + (uint32_t)idx * 2u - 2u)); /* 0x0BDA20 adda.w */
    for (;;) {                                         /* 0x0BDA24..0x0BDA2A */
        if ((int16_t)d1 <= (int16_t)rd16(m, a0))
            break;
        a0 += 4u;
    }
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);             /* 0x0BDA2C move.w (a0)+,d0 */
    a0 += 2u;
    a0 += s_sx16(rd16(m, a0));                         /* 0x0BDA2E adda.w (a0),a0 */
    goto search;

oob:
    /* 0x0BD9BC..0x0BD9C6: off the map -> D0.w = 0x7FFF, A0 = 0x0BD5AE */
    d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;
    a0 = 0x000BD5AEu;

search:
    a2 = 0x0041B81Cu;                                  /* 0x0BDA30 lea.l $41b81c.l,a2 */

    /* 0x0BDA36 tst.w d3 ; 0x0BDA38 bne.b $bda8e -- D3 = 0xFF here, so the
     * 0x0BDA8E arm runs; the 0x0BDA3A arm below stays for the shared tail. */
    if ((uint16_t)d3 != 0u)
        goto variant_alt;

    /* 0x0BDA3A..0x0BDA86: boxes {cmp2 0x2C, edge 0x24} and {cmp2 0x3C, edge 0x34} */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);    /* 0x0BDA3A */
    if ((int16_t)d3 < 0)                               /* 0x0BDA40 bmi */
        goto done;
    for (;;) {
        a1 = rd32(m, a2);                              /* 0x0BDA44 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x0024u) != 0u) {             /* 0x0BDA46 tst.l */
            if (!s_outside(m, a1 + 0x002Cu, (uint16_t)d2)) {           /* 0x0BDA4C bcs */
                w = rd16(m, a1 + 0x0024u);
                if ((int16_t)d0 > (int16_t)w &&                       /* 0x0BDA54 ble */
                    (int16_t)d1 <= (int16_t)w) {                      /* 0x0BDA5A bgt */
                    d0 = (d0 & 0xFFFF0000u) | w;           /* 0x0BDA60 */
                    a0 = a1 + 0x002Cu;                     /* 0x0BDA64 */
                }
            }
        }
        if (!s_outside(m, a1 + 0x003Cu, (uint16_t)d2)) {              /* 0x0BDA68 */
            w = rd16(m, a1 + 0x0034u);
            if ((int16_t)d0 > (int16_t)w &&                           /* 0x0BDA70 */
                (int16_t)d1 <= (int16_t)w) {                          /* 0x0BDA76 */
                d0 = (d0 & 0xFFFF0000u) | w;               /* 0x0BDA7C */
                a0 = a1 + 0x003Cu;                         /* 0x0BDA80 */
            }
        }
        if ((uint16_t)d3 == 0u)                        /* 0x0BDA84 dbra d3,$bda44 */
            break;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
    }
    goto done;

variant_alt:
    /* 0x0BDA8E..0x0BDAD8: boxes {cmp2 0x24, edge 0x2C} and {cmp2 0x34, edge 0x3C} */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);    /* 0x0BDA8E */
    if ((int16_t)d3 < 0)                               /* 0x0BDA94 bmi */
        goto done;
    for (;;) {
        a1 = rd32(m, a2);                              /* 0x0BDA96 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x0024u) != 0u) {             /* 0x0BDA98 tst.l */
            if (!s_outside(m, a1 + 0x0024u, (uint16_t)d2)) {           /* 0x0BDA9E */
                w = rd16(m, a1 + 0x002Cu);
                if ((int16_t)d0 > (int16_t)w &&                       /* 0x0BDAA6 */
                    (int16_t)d1 <= (int16_t)w) {                      /* 0x0BDAB0 */
                    d0 = (d0 & 0xFFFF0000u) | w;           /* 0x0BDAB2 */
                    a0 = a1 + 0x0024u;                     /* 0x0BDAB6 */
                }
            }
        }
        if (!s_outside(m, a1 + 0x0034u, (uint16_t)d2)) {              /* 0x0BDABA */
            w = rd16(m, a1 + 0x003Cu);
            if ((int16_t)d0 > (int16_t)w &&                           /* 0x0BDAC2 */
                (int16_t)d1 <= (int16_t)w) {                          /* 0x0BDACC */
                d0 = (d0 & 0xFFFF0000u) | w;               /* 0x0BDACE */
                a0 = a1 + 0x0034u;                         /* 0x0BDAD2 */
            }
        }
        if ((uint16_t)d3 == 0u)                        /* 0x0BDAD6 dbra d3,$bda96 */
            break;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
    }

done:
    /* 0x0BDADA movem.l (a7)+,d2-d4/a1-a2 ; rts */
    d2 = rd32(m, fp + 0u);
    d3 = rd32(m, fp + 4u);
    d4 = rd32(m, fp + 8u);
    a1 = rd32(m, fp + 12u);
    a2 = rd32(m, fp + 16u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;
}

int Ea_14F4EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t fp = sp - 12u;                            /* 0x14F4EC movem.l d1-d2/a1 */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a1;

    r->a[7] = fp;
    wr32(m, fp + 0u, d1);
    wr32(m, fp + 4u, d2);
    wr32(m, fp + 8u, r->a[1]);

    a1 = rd32(m, fp + 0x14u);                          /* 0x14F4F0 movea.l $14(a7),a1 */
    d2 = set_word(d2, rd16(m, a1 + 0x0A4u));           /* 0x14F4F4 move.w $a4(a1),d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x2Au)); /* 0x14F4F8 addi.w #$2a,d2 */
    d1 = set_word(d1, rd16(m, fp + 0x12u));            /* 0x14F4FC move.w $12(a7),d1 */
    d0 = set_word(d0, rd16(m, fp + 0x10u));            /* 0x14F500 move.w $10(a7),d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F50Au);                        /* 0x14F504 jsr $bd8ce.l */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    if ((int16_t)d2 < (int16_t)(uint16_t)d0)           /* 0x14F50A cmp.w d0,d2 ; blt */
        goto fail;

    d1 = set_word(d1, rd16(m, fp + 0x12u));            /* 0x14F510 move.w $12(a7),d1 */
    d0 = set_word(d0, rd16(m, fp + 0x10u));            /* 0x14F514 move.w $10(a7),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F51Eu);                        /* 0x14F518 jsr $bd9f2.l */
    s_BD9F2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    if ((int16_t)d2 > (int16_t)(uint16_t)d0)           /* 0x14F51E cmp.w d0,d2 ; bgt */
        goto fail;

    d0 = set_word(d0, rd16(m, a1 + 0x0A0u));           /* 0x14F524 move.w $a0(a1),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u));  /* 0x14F528 addq.w #$8,d0 */
    d0 = set_word(d0,                                   /* 0x14F52A sub.w $10(a7),d0 */
                  (uint16_t)((uint16_t)d0 - (uint16_t)rd16(m, fp + 0x10u)));
    d1 = set_word(d1, (uint16_t)d0);                   /* 0x14F52E move.w d0,d1 */
    if ((uint16_t)d1 == 0u)                            /* 0x14F530 bne.b $14f538 */
        d0 = set_word(d0, 1u);                         /* 0x14F534 move.w #$1,d0 */
    if (s_outside(m, fp + 0x18u, (uint16_t)d1))        /* 0x14F538 cmp2.w ; bcs */
        goto fail;

    /* 0x14F542 movem.l (a7)+,d1-d2/a1 ; rts */
    r->d[0] = d0;
    r->d[1] = rd32(m, fp + 0u);
    r->d[2] = rd32(m, fp + 4u);
    r->a[1] = rd32(m, fp + 8u);
    r->a[7] = sp + 4u;
    return 0;

fail:
    r->d[0] = 0u;                                      /* 0x14F548 moveq #$0,d0 */
    r->d[1] = rd32(m, fp + 0u);                        /* 0x14F54A movem.l (a7)+ */
    r->d[2] = rd32(m, fp + 4u);
    r->a[1] = rd32(m, fp + 8u);
    r->a[7] = sp + 4u;                                 /* 0x14F54E rts */
    return 0;
}
