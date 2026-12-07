/* ROM 0x15AB0E: arm one sprite record of the A4 object.  D0 selects the record
 * (+0xD8) and, with the word at A5-0x7EC0 added, indexes the 0xB0B / 0xBBBB /
 * 0xCBFB marker words of the 0x626200 blit buffer: a marker selects the
 * 0x150F1C copy-out plus the 0x150DF0 marker fill and -1 in A5+0x4DC8,
 * anything else falls into the 0x159F9A script.  Either way +0x56 = 0x3C,
 * +0xD6 = A5+0x1BC6, +0x64/+0x68 cleared, +0x90 = 0x3100, and 0x14F550
 * re-seats the collision box at the object's (+0x46, +0x4A). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* ROM 0x0BD516: solid-bit probe of the map cell at (D0, D1); 0xFFFF through D0
 * with A0 = the cell when the bit is set, 0 otherwise. */
static uint32_t sub_0BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0;

    /* 0x0BD516 sub.w 0x998(a5),d0 ; 0x0BD51A asr.w #2,d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u)) >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Cu))       /* 0x0BD51C..0x0BD520 bcc */
        goto lBD542;
    /* 0x0BD522 sub.w 0x99A(a5),d1 ; 0x0BD526 asr.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au)) >> 1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x99Eu))       /* 0x0BD528..0x0BD52C bcc */
        goto lBD542;
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0BD52E ext.l d0 */
    /* 0x0BD530 movea.l 0x994(a5),a0 ; 0x0BD534 adda.w (a0,d1.w*2),a0 */
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((EA_MAP_BIT(m, a0, d0)) != 0u ? 0x00FFu : 0x0000u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0;
    *a0_out = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    return d0;

lBD542:
    /* 0x0BD542 moveq #0,d0 ; 0x0BD544 rts */
    r->d[0] = 0u;
    r->d[1] = d1;
    *a0_out = r->a[0];
    return 0u;
}

/* ROM 0x0BD546: 0 when the cell is free, 0xFFFF when solid, else 1/2 for the
 * first collision rectangle (0x41B81C list) that spans (D0, D1). */
static uint32_t sub_0BD546(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, probe;
    uint16_t d2w;

    /* 0x0BD546 movem.w d0-d1,-(a7): D1 goes in first, so D0 ends up on top */
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x000BD54Cu);               /* 0x0BD54A bsr 0xBD516 */
    probe = sub_0BD516(m, r, &a0);
    d0 = probe;                                 /* the callee's result */
    r->a[7] += 4u;                              /* the callee's rts */
    /* 0x0BD54C movem.w (a7)+,d0-d1: both low words come back sign-extended */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    *a0_out = a0;
    /* 0x0BD550 bne 0x0BD59C tests the probe's flags (the movem above does not
     * touch them), so the branch follows the probe result, not the restored D0.
     * 0x0BD59C is a bare rts: the solid cell leaves D0/D1 restored and A0 = cell. */
    if (probe != 0u)
        return d0;
    /* 0x0BD552 tst.w 0x41B818 ; 0x0BD558 bmi 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;                           /* 0x0BD59A moveq #0,d0 */
        return 0u;
    }
    push_long(m, r, r->a[1]);                   /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                 /* 0x0BD55E move.w 0x41B818,d2 */
    {
        uint32_t a1 = 0x0041B81Cu;              /* 0x0BD564 lea 0x41B81C,a1 */
        for (;;) {
            a0 = rd32(m, a1);                   /* 0x0BD56A movea.l (a1)+,a0 */
            a1 += 4u;
            /* 0x0BD56C cmp2.w 0x34(a0),d0 ; 0x0BD572 bcs 0x0BD57C */
            if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a0 + 0x34u)) {
                /* 0x0BD574 cmp2.w 0x3C(a0),d1 ; 0x0BD57A bcc 0x0BD5A6 */
                if ((int16_t)(uint16_t)d1 >= (int16_t)rd16(m, a0 + 0x3Cu)) {
                    r->d[2] = rd32(m, r->a[7]);
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = (d0 & 0xFFFF0000u) | 1u;  /* 0x0BD5A6 moveq #1,d0 */
                    *a0_out = a0;
                    return r->d[0];
                }
            }
            /* 0x0BD57C tst.l 0x24(a0) ; 0x0BD580 beq 0x0BD592 */
            if (rd32(m, a0 + 0x24u) != 0u) {
                /* 0x0BD582 cmp2.w 0x24(a0),d0 ; 0x0BD588 bcs 0x0BD592 */
                if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a0 + 0x24u)) {
                    /* 0x0BD58A cmp2.w 0x2C(a0),d1 ; 0x0BD590 bcc 0x0BD59E */
                    if ((int16_t)(uint16_t)d1 >= (int16_t)rd16(m, a0 + 0x2Cu)) {
                        r->d[2] = rd32(m, r->a[7]);
                        r->a[1] = rd32(m, r->a[7] + 4u);
                        r->a[7] += 8u;
                        r->d[0] = (d0 & 0xFFFF0000u) | 2u;  /* 0x0BD59E moveq #2,d0 */
                        *a0_out = a0;
                        return r->d[0];
                    }
                }
            }
            d2w = (uint16_t)(d2w - 1u);          /* 0x0BD592 dbra d2 */
            if (d2w == 0xFFFFu)
                break;
        }
    }
    r->d[2] = rd32(m, r->a[7]);                 /* 0x0BD596 movem.l (a7)+ */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                               /* 0x0BD59A moveq #0,d0 */
    *a0_out = a0;
    return 0u;
}

/* ROM 0x0BD9F2: walk the 0x988 column map for (D0, D1) and then the 0x41B81C
 * rectangle list, returning through D0/A0 the first rectangle that contains the
 * point; 0x7FFF with A0 = 0x0BD5AE when the coordinate is off the map. */
static void sub_0BD9F2(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out,
                       uint32_t *d0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3, d4, a0, a2;
    uint16_t count;

    /* 0x0BD9F2 movem.l d2-d4/a1-a2,-(a7) stores the highest register first */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);

    d3 = 0xFFFFFFFFu;                           /* 0x0BD9F6 moveq #-1,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;     /* 0x0BD9F8 move.w d0,d2 */
    /* 0x0BD9FA move.w d1,d4 ; 0x0BD9FC sub.w 0x99A(a5),d4 */
    d4 = (d1 & 0xFFFF0000u)
         | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au));
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d4 >> 1);  /* asr.w #1 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Eu))   /* 0x0BDA02..0x0BDA06 bcc 0x0BD9BC */
        goto lBD9BC;
    d4 = (d0 & 0xFFFF0000u)
         | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u));
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d4 >> 2);  /* asr.w #2 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Cu))   /* 0x0BDA10..0x0BDA14 bcc */
        goto lBD9BC;
    /* 0x0BDA16 movea.l 0x988(a5),a0 ; 0x0BDA1A move.w (a0,d4.w*2),d4 */
    a0 = rd32(m, a5 + 0x988u);
    d4 = (d4 & 0xFFFF0000u)
         | rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2));
    /* 0x0BDA1E neg.w d4 ; 0x0BDA20 adda.w -2(a0,d4.w*2),a0 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d4);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u
            + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2));
    a0 -= 4u;                                   /* 0x0BDA24 subq.w #4,a0 */
    a0 += 4u;                                   /* 0x0BDA26 addq.w #4,a0 */
    /* 0x0BDA28 cmp.w (a0),d1 ; 0x0BDA2A bgt 0x0BDA26 */
    while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0))
        a0 += 4u;
    /* 0x0BDA2C move.w (a0)+,d0 ; 0x0BDA2E adda.w (a0),a0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);

lBDA30:                                         /* 0x0BDA30 */
    a2 = 0x0041B81Cu;
    /* 0x0BDA36 tst.w d3 ; 0x0BDA38 bne 0x0BDA8E */
    if ((uint16_t)d3 != 0u)
        goto lBDA8E;

    /* 0x0BDA3A movem.l (0x41B818),d3 ; 0x0BDA40 bmi 0x0BDADA */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);
    if ((int16_t)d3 < 0)
        goto lBDADA;
    count = (uint16_t)d3;
    for (;;) {                                  /* 0x0BDA44 */
        uint32_t a1 = rd32(m, a2);              /* 0x0BDA44 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BDA46 tst.l 0x24(a1) */
            /* 0x0BDA4C cmp2.w 0x2C(a1),d2 ; 0x0BDA52 bcs 0x0BDA68 */
            if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x2Cu)) {
                /* 0x0BDA54 cmp.w 0x24(a1),d0 ; 0x0BDA58 ble 0x0BDA68 */
                if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x24u)) {
                    /* 0x0BDA5A cmp.w 0x24(a1),d1 ; 0x0BDA5E bgt 0x0BDA68 */
                    if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x24u)) {
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x24u);
                        a0 = a1 + 0x24u;
                    }
                }
            }
        }
        /* 0x0BDA68 cmp2.w 0x3C(a1),d2 ; 0x0BDA6E bcs 0x0BDA84 */
        if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x3Cu)) {
            /* 0x0BDA70 cmp.w 0x34(a1),d0 ; 0x0BDA74 ble 0x0BDA84 */
            if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x34u)) {
                /* 0x0BDA76 cmp.w 0x34(a1),d1 ; 0x0BDA7A bgt 0x0BDA84 */
                if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x34u)) {
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x34u);
                    a0 = a1 + 0x3Cu;
                }
            }
        }
        count = (uint16_t)(count - 1u);         /* 0x0BDA84 dbra d3 */
        if (count == 0xFFFFu)
            break;
    }
    goto lBDADA;

lBDA8E:                                         /* 0x0BDA8E */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);
    if ((int16_t)d3 < 0)                        /* 0x0BDA94 bmi 0x0BDADA */
        goto lBDADA;
    count = (uint16_t)d3;
    for (;;) {                                  /* 0x0BDA96 */
        uint32_t a1 = rd32(m, a2);              /* 0x0BDA96 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BDA98 tst.l 0x24(a1) */
            /* 0x0BDA9E cmp2.w 0x24(a1),d2 ; 0x0BDAA4 bcs 0x0BDABA */
            if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x24u)) {
                /* 0x0BDAA6 cmp.w 0x2C(a1),d0 ; 0x0BDAAA ble 0x0BDABA */
                if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x2Cu)) {
                    /* 0x0BDAAC cmp.w 0x2C(a1),d1 ; 0x0BDAB0 bgt 0x0BDABA */
                    if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x2Cu)) {
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x2Cu);
                        a0 = a1 + 0x24u;
                    }
                }
            }
        }
        /* 0x0BDABA cmp2.w 0x34(a1),d2 ; 0x0BDAC0 bcs 0x0BDAD6 */
        if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x34u)) {
            /* 0x0BDAC2 cmp.w 0x3C(a1),d0 ; 0x0BDAC6 ble 0x0BDAD6 */
            if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x3Cu)) {
                /* 0x0BDAC8 cmp.w 0x3C(a1),d1 ; 0x0BDACC bgt 0x0BDAD6 */
                if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x3Cu)) {
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x3Cu);
                    a0 = a1 + 0x34u;
                }
            }
        }
        count = (uint16_t)(count - 1u);         /* 0x0BDAD6 dbra d3 */
        if (count == 0xFFFFu)
            break;
    }
    goto lBDADA;

lBD9BC:                                         /* 0x0BD9BC */
    d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;
    a0 = 0x000BD5AEu;
    goto lBDA30;

lBDADA:                                         /* 0x0BDADA movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7]);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[0] = d0;
    *a0_out = a0;
    *d0_out = d0;
}

/* ROM 0x14F550: copy the collision rectangle found at (A4+0x46, A4+0x4A) into
 * A4+0xBC..0xC4 and keep its pointer at A4+0xC6 only when 0xBD546 reports it. */
static void sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;
    uint32_t dummy;

    /* 0x14F550 move.w 0x4A(a4),d1 ; 0x14F554 move.w 0x46(a4),d0 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F55Eu);               /* 0x14F558 jsr 0xBD9F2 */
    sub_0BD9F2(m, r, &a0, &dummy);
    d0 = r->d[0];
    wr16(m, a4 + 0xBCu, (uint16_t)d0);          /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, a0));           /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 2u));      /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 4u));      /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 6u));      /* 0x14F572 */
    /* 0x14F578 move.w d0,d1 ; 0x14F57A move.w 0x46(a4),d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F584u);               /* 0x14F57E jsr 0xBD546 */
    d0 = sub_0BD546(m, r, &a0);
    if ((int32_t)d0 > 0) {                      /* 0x14F584 ble 0x14F58E */
        wr32(m, a4 + 0xC6u, a0);                /* 0x14F588 move.l a0,0xC6(a4) */
    } else {
        wr32(m, a4 + 0xC6u, 0u);                /* 0x14F58E move.l #0,0xC6(a4) */
    }
    /* D0/D1 stay as 0xBD546's movem.w restore left them: nothing reloads them. */
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x14F596 rts */
}

/* ROM 0x150F1C: copy the word run [D6..D7] (clamped to the 0x150E6E/0x150E70
 * pair, [0, 0xE7]) from the 0x626200 source into 0x41DB64, both shifted by the
 * A5-0x7EC0 row offset; does nothing while A5+0x1C36 is set. */
static void sub_150F1C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a6 = r->a[7] - 4u;           /* 0x150F1C link.w a6,#0 */
    const uint32_t sp = r->a[7] - 4u - 16u;     /* after movem.l d5-d7/a1 */
    const uint16_t lo = rd16(m, 0x00150E6Eu), hi = rd16(m, 0x00150E70u);
    uint32_t a0, a1, d6, d7;

    /* 0x150F20 movem.l d5-d7/a1,-(a7) */
    wr32(m, a6 - 16u, r->d[5]);
    wr32(m, a6 - 12u, r->d[6]);
    wr32(m, a6 - 8u, r->d[7]);
    wr32(m, a6 - 4u, r->a[1]);
    (void)sp;

    /* 0x150F24 tst.w 0x1C36(a5) ; 0x150F28 bne 0x150F8A */
    if (rd16(m, a5 + 0x1C36u) != 0u)
        goto l150F8A;
    /* 0x150F2C movea.l 0x8(a6),a0 ; 0x150F30 adda.w -0x7EC0(a5),a0 */
    a0 = rd32(m, a6 + 8u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
    /* 0x150F34 lea 0x41DB64,a1 ; 0x150F3A adda.w -0x7EC0(a5),a1 */
    a1 = 0x0041DB64u;
    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);   /* 0x150F3E */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);   /* 0x150F42 */

    /* 0x150F46 cmp2.w 0x150E6E(pc),d6 ; 0x150F4C bcc 0x150F5E */
    if ((int16_t)(uint16_t)d6 >= (int16_t)lo) {
        /* 0x150F4E cmp.w 0x150E6E(pc),d6 ; 0x150F52 bgt 0x150F5A */
        if ((int16_t)(uint16_t)d6 > (int16_t)lo)
            d6 = (d6 & 0xFFFF0000u) | hi;       /* 0x150F5A move.w 0x150E70(pc),d6 */
        else
            d6 = (d6 & 0xFFFF0000u) | lo;       /* 0x150F54 move.w 0x150E6E(pc),d6 */
    }
    /* 0x150F5E cmp2.w 0x150E6E(pc),d7 ; 0x150F64 bcc 0x150F76 */
    if ((int16_t)(uint16_t)d7 >= (int16_t)lo) {
        if ((int16_t)(uint16_t)d7 > (int16_t)lo)    /* 0x150F66..0x150F6A bgt */
            d7 = (d7 & 0xFFFF0000u) | hi;       /* 0x150F72 */
        else
            d7 = (d7 & 0xFFFF0000u) | lo;       /* 0x150F6C */
    }
    /* 0x150F76 cmp.w d6,d7 ; 0x150F78 ble 0x150F7E ; 0x150F7C exg.l d6,d7 */
    if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {
        uint32_t t = d6;
        d6 = d7;
        d7 = t;
    }
    for (;;) {                                  /* 0x150F7E */
        uint16_t w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2));
        wr16(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2), w);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6)   /* 0x150F88 ble loop */
            break;
    }
l150F8A:                                        /* 0x150F8A movem.l (a7)+ */
    r->a[7] = a6 - 16u;
    r->d[5] = rd32(m, r->a[7]);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = a6 + 4u;                          /* unlk + rts */
}

/* ROM 0x150DF0: fill the word run [D6..D7] of the 0x626200 buffer with D0, the
 * bounds clamped the same way; when D6 was clamped it also fills the run up to
 * D7.  Does nothing while A5+0x1C36 is set. */
static void sub_150DF0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a6 = r->a[7] - 4u;           /* 0x150DF0 link.w a6,#0 */
    const uint16_t lo = rd16(m, 0x00150E6Eu), hi = rd16(m, 0x00150E70u);
    uint32_t a0, d0 = r->d[0], d5, d6, d7;

    /* 0x150DF4 movem.l d5-d7,-(a7) */
    wr32(m, a6 - 12u, r->d[5]);
    wr32(m, a6 - 8u, r->d[6]);
    wr32(m, a6 - 4u, r->d[7]);

    if (rd16(m, a5 + 0x1C36u) != 0u)            /* 0x150DF8 bne 0x150E66 */
        goto l150E66;
    a0 = rd32(m, a6 + 8u);                      /* 0x150E00 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);   /* 0x150E04 */
    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);        /* 0x150E08 */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);        /* 0x150E0C */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x10u);             /* 0x150E10 */
    d5 = 0u;                                    /* 0x150E14 moveq #0,d5 */

    /* 0x150E16 cmp2.w 0x150E6E(pc),d6 ; 0x150E1C bcc 0x150E30 */
    if ((int16_t)(uint16_t)d6 >= (int16_t)lo) {
        d5 = 1u;                                /* 0x150E1E moveq #1,d5 */
        if ((int16_t)(uint16_t)d6 > (int16_t)lo)    /* 0x150E20..0x150E24 bgt */
            d6 = (d6 & 0xFFFF0000u) | hi;       /* 0x150E2C */
        else
            d6 = (d6 & 0xFFFF0000u) | lo;       /* 0x150E26 */
    }
    /* 0x150E30 cmp2.w 0x150E6E(pc),d7 ; 0x150E36 bcc 0x150E54 */
    if ((int16_t)(uint16_t)d7 >= (int16_t)lo) {
        if ((uint16_t)d5 != 0u)                 /* 0x150E38 tst.w d5 ; bne 0x150E66 */
            goto l150E66;
        if ((uint16_t)d7 != (uint16_t)d6) {     /* 0x150E3E cmp.w d6,d7 ; beq 0x150E66 */
            if ((int16_t)(uint16_t)d7 > (int16_t)lo)    /* 0x150E44..0x150E48 bgt */
                d7 = (d7 & 0xFFFF0000u) | hi;   /* 0x150E50 */
            else
                d7 = (d7 & 0xFFFF0000u) | lo;   /* 0x150E4A */
        } else {
            goto l150E66;
        }
    }
    /* 0x150E54 cmp.w d6,d7 ; 0x150E56 ble 0x150E5C ; 0x150E5A exg.l d6,d7 */
    if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6) {
        uint32_t t = d6;
        d6 = d7;
        d7 = t;
    }
    for (;;) {                                  /* 0x150E5C move.w d0,(a0,d7.w*2) */
        wr16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2), (uint16_t)d0);
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
        if ((int16_t)(uint16_t)d7 > (int16_t)(uint16_t)d6)   /* 0x150E64 ble loop */
            break;
    }
l150E66:                                        /* 0x150E66 movem.l (a7)+ */
    r->d[5] = rd32(m, a6 - 12u);
    r->d[6] = rd32(m, a6 - 8u);
    r->d[7] = rd32(m, a6 - 4u);
    r->a[7] = a6 + 4u;                          /* unlk + rts */
}

static int ea_15ab0e_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, d1, d3, a0;
    uint16_t w;

    /* 0x15AB0E subq.w #1,d0 ; 0x15AB10 move.w d0,0xD8(a4) */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u);
    wr16(m, a4 + 0xD8u, (uint16_t)d0);
    /* 0x15AB14 lea 0x626200,a0 ; 0x15AB1A move.w -0x7EC0(a5),d1 ; ext.l */
    a0 = 0x00626200u;
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
    a0 += d1;                                   /* 0x15AB20 adda.l d1,a0 */
    /* 0x15AB22 move.w d0,d3 ; 0x15AB24 addi.w #0x10,d3 */
    d3 = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x10u);

    /* 0x15AB28 cmpi.w #0xB0B,(a0,d3.w*2) ; 0x15AB2E beq.w 0x15AB86 */
    {
        uint32_t ea = a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2);
        if (rd16(m, ea) == 0x0B0Bu)
            goto l15AB86;
        /* 0x15AB32 cmpi.w #0xBBBB ; 0x15AB38 beq.w 0x15AB4A */
        if (rd16(m, ea) != 0xBBBBu) {
            /* 0x15AB3C cmpi.w #0xCBFB ; 0x15AB42 beq.w 0x15AB4A */
            if (rd16(m, ea) != 0xCBFBu)
                goto l15AB86;                   /* 0x15AB46 bra.w 0x15AB86 */
        }
    }
    /* 0x15AB4A: copy the run out, then refill it with the marker */
    push_word(m, r, (uint16_t)r->d[2]);         /* 0x15AB4A move.w d2,-(a7) */
    push_word(m, r, (uint16_t)d0);              /* 0x15AB4C move.w d0,-(a7) */
    push_long(m, r, 0x00626200u);               /* 0x15AB4E pea 0x626200 */
    push_long(m, r, 0x0015AB5Au);               /* 0x15AB54 jsr 0x150F1C */
    sub_150F1C(m, r);
    r->a[7] += 8u;                              /* 0x15AB5A lea 0x8(a7),a7 */
    push_word(m, r, 0x0B0Bu);                   /* 0x15AB5E move.w #0xB0B,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);         /* 0x15AB62 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)d0);              /* 0x15AB64 move.w d0,-(a7) */
    push_long(m, r, 0x00626200u);               /* 0x15AB66 pea 0x626200 */
    push_long(m, r, 0x0015AB72u);               /* 0x15AB6C jsr 0x150DF0 */
    sub_150DF0(m, r);
    r->a[7] += 0xAu;                            /* 0x15AB72 lea 0xA(a7),a7 */
    wr16(m, a5 + 0x4DC8u, 0xFFFFu);             /* 0x15AB76 move.w #-1,0x4DC8(a5) */
    wr16(m, a4 + 0x56u, 0x003Cu);               /* 0x15AB7C move.w #0x3C,0x56(a4) */
    goto l15ABA0;                               /* 0x15AB82 bra.w 0x15ABA0 */

l15AB86:                                        /* 0x15AB86 */
    wr16(m, a4 + 0x56u, 0x003Cu);
    wr32(m, a4 + 0x1Cu, 0x00159F9Au);           /* 0x15AB8C move.l #0x159F9A,0x1C(a4) */
    a0 = a4 + 0x34u;                            /* 0x15AB94 lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, a0);                    /* 0x15AB98 move.l a0,0x20(a4) */
    wr16(m, a4 + 0x44u, 0u);                    /* 0x15AB9C clr.w 0x44(a4) */

l15ABA0:                                        /* 0x15ABA0 */
    w = rd16(m, a5 + 0x1BC6u);                  /* 0x15ABA0 move.w 0x1BC6(a5),0xD6(a4) */
    wr16(m, a4 + 0xD6u, w);
    wr32(m, a4 + 0x64u, 0u);                    /* 0x15ABA6 clr.l 0x64(a4) */
    wr32(m, a4 + 0x68u, 0u);                    /* 0x15ABAA clr.l 0x68(a4) */
    wr32(m, a4 + 0x90u, 0x00003100u);           /* 0x15ABAE move.l #0x3100,0x90(a4) */
    /* 0x15ABB6 move.w 0x4A(a4),-(a7) ; 0x15ABBA move.w 0x46(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x4Au));
    push_word(m, r, rd16(m, a4 + 0x46u));
    push_long(m, r, 0x0015ABC4u);               /* 0x15ABBE jsr 0x14F550 */
    sub_14F550(m, r);
    r->a[7] += 4u;                              /* 0x15ABC4 addq.w #4,a7 */
    r->d[3] = d3;
    r->a[7] += 4u;                              /* 0x15ABC6 rts */
    return 0;
}

/* 0x15AB0E leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15AB0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15ab0e_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
