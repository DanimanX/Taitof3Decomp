/* ROM 0x159D2A: resolve the floor/height D0.w+3 of the actor at A4: ask
 * 0x0BD5D8 for the floor record under (D3.w, D4.w), compare the resulting
 * height (minus the A5+0x1BC6 origin) with the CMP2 bounds {0,0xE8}, and either
 * re-arm the 0x159808 state table or, when the drop distance D2.w - height is
 * under 0x38, look the map cell up in the 0x626200 tile map: a 0x0B0B cell just
 * re-arms the state, a 0xBBBB/0xCBFB cell also rewrites the row through
 * 0x150F1C/0x150DF0 and clears the A5+0x4DC8 latch. The common tail stores the
 * origin word, clears A4+0x64/0x68, sets A4+0x90 = 0x3100 and refreshes the
 * geometry block via 0x14F550. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / disp16). */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (addr),Dn: BCC means "inside" the signed inclusive {lo,hi} pair. */
static int cmp2_inside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);

    return !((int16_t)v < lo || (int16_t)v > hi);
}

/* ROM 0x0BD5D8: floor lookup -- strip table at A5+0x984, walk rows by D1.w,
 * return the row key in D0.w and its record in A0 (off-map: 0x8000/0x0BD5AE).
 * Only D0/D2/A0 change; D2 is saved word-sized on the stack. */
static void s_0BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    uint16_t v, saved_d2 = (uint16_t)d2;

    push_word(m, r, saved_d2);                         /* 0x0BD5D8 move.w d2,-(a7) */

    v = asr_w((uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD5DA..0x0BD5DE */
    if (v >= rd16(m, a5 + 0x099Cu))                    /* 0x0BD5E0 bcc $bd612 */
        goto off_map;

    d2 = (d2 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)); /* 0x0BD5E6/0x0BD5E8 */
    d2 = (d2 & 0xFFFF0000u) | asr_w((uint16_t)d2, 1);  /* 0x0BD5EC */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))         /* 0x0BD5EE bcc $bd612 */
        goto off_map;

    a0 = rd32(m, a5 + 0x0984u);                        /* 0x0BD5F4 */
    d0 = (d0 & 0xFFFF0000u) |
         rd16(m, a0 + (uint32_t)(((int32_t)(int16_t)v) * 2)); /* 0x0BD5F8 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);  /* 0x0BD5FC neg.w */
    /* 0x0BD5FE adda.w -$2(a0,d0.w*2),a0 : the index is scaled by 2 */
    a0 = a0 + sx16(rd16(m, a0 + sx16((uint16_t)d0) * 2u - 2u));
    a0 -= 4u;                                          /* 0x0BD602 subq.w #4,a0 */
    a0 += 4u;                                          /* 0x0BD604 addq.w #4,a0 */
    while ((int16_t)d1 < (int16_t)rd16(m, a0))         /* 0x0BD606 cmp.w (a0),d1 ; blt */
        a0 += 4u;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);             /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 = a0 + sx16(rd16(m, a0));                       /* 0x0BD60C adda.w (a0),a0 */
    goto done;

off_map:
    d0 = (d0 & 0xFFFF0000u) | 0x8000u;                 /* 0x0BD612 */
    a0 = 0x000BD5AEu;                                  /* 0x0BD616 */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (d2 & 0xFFFF0000u) | rd16(m, r->a[7]);   /* 0x0BD60E move.w (a7)+,d2 */
    r->a[0] = a0;
    r->a[7] += 6u;                                     /* (a7)+ pop, then rts */
}

/* ROM 0x0BD516: cell-flag probe -- map the point into the A5+0x998/0x99A grid,
 * index the table at A5+0x994 and test bit 0 of the byte found there. Returns
 * 0xFFFF when the bit is set, 0 when clear or off-map (D0.w decides the Z flag
 * the 0x0BD546 caller branches on). */
static int s_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;
    uint16_t v;
    int bit;

    v = asr_w((uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD516..0x0BD51A */
    if (v >= rd16(m, a5 + 0x099Cu)) {                   /* 0x0BD51C bcc $bd542 */
        r->d[0] = 0u;                                  /* 0x0BD542 moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    d0 = (d0 & 0xFFFF0000u) | v;
    d1 = (d1 & 0xFFFF0000u) |
         asr_w((uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)), 1); /* 0x0BD522..0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {        /* 0x0BD528 bcc $bd542 */
        r->d[0] = 0u;
        r->d[1] = d1;
        r->a[7] += 4u;
        return 0;
    }

    d0 = sx16((uint16_t)d0);                           /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                        /* 0x0BD530 */
    a0 = a0 + sx16(rd16(m, a0 + ((int32_t)(int16_t)(uint16_t)d1 * 2))); /* 0x0BD534 */
    bit = (EA_MAP_BIT(m, a0, v)) != 0u;                  /* 0x0BD538 bftst (a0){0:1} */
    d0 = (d0 & 0xFFFF0000u) | (bit ? 0xFFFFu : 0x0000u); /* 0x0BD53C sne.b ; 0x0BD53E ext.w */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return bit;
}

/* ROM 0x0BD546: 0 (/ 0xFFFF from 0x0BD516), 1 or 2 classifying the point
 * against the box slots of the objects at 0x41B81C; A0 ends on the matching
 * record (or on the 0x0BD516 probe byte). */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0, a1;
    uint16_t saved0 = (uint16_t)d0, saved1 = (uint16_t)d1;
    uint16_t cnt;
    int res, bit;

    r->a[7] -= 4u;                                     /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, saved0);
    wr16(m, r->a[7] + 2u, saved1);
    push_long(m, r, 0x0BD54Cu);                        /* 0x0BD54A bsr $bd516 */
    bit = s_0BD516(m, r);

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(saved0);             /* 0x0BD54C movem.w (a7)+,d0-d1 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(saved1);
    r->a[7] += 4u;

    if (bit) {                                         /* 0x0BD550 bne $bd59c */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[7] += 4u;
        return -1;
    }

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {           /* 0x0BD552 tst.w ; bmi $bd59a */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->d[1] = d1;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    cnt = rd16(m, 0x0041B818u);                        /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 */
    res = 0;
    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (cmp2_inside(m, a0 + 0x0034u, (uint16_t)d0)) {      /* 0x0BD56C bcs */
            if (cmp2_inside(m, a0 + 0x003Cu, (uint16_t)d1)) {  /* 0x0BD574 bcc $bd5a6 */
                res = 1;
                break;
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {             /* 0x0BD57C tst.l ; beq */
            if (cmp2_inside(m, a0 + 0x0024u, (uint16_t)d0) &&     /* 0x0BD582 bcs */
                cmp2_inside(m, a0 + 0x002Cu, (uint16_t)d1)) {     /* 0x0BD58A bcc $bd59e */
                res = 2;
                break;
            }
        }
        if (cnt == 0u)                                 /* 0x0BD592 dbra d2 */
            break;
        cnt--;
    }

    /* 0x0BD596/0x0BD5A6/0x0BD59E movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = (uint32_t)res;                           /* 0x0BD59A/0x0BD5A2/0x0BD5AA moveq */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return res;
}

/* ROM 0x14F550: copy the geometry words of the floor record at (A4+0x46,
 * A4+0x4A) into A4+0xBC..0xC4 and keep its pointer at A4+0xC6 only when the
 * classification of 0x0BD546 is positive. */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d1;
    int res;

    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);  /* 0x14F550 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);  /* 0x14F554 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F55Eu);                        /* 0x14F558 jsr $bd9f2 */
    Ea_0BD9F2(m, r);

    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);               /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0u));           /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 2u));           /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 4u));           /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 6u));           /* 0x14F572 */

    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)d0;       /* 0x14F578 move.w d0,d1 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x14F57A */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F584u);                        /* 0x14F57E jsr $bd546 */
    res = s_0BD546(m, r);

    if (res > 0) {                                     /* 0x14F584 ble $14f58e */
        wr32(m, a4 + 0x00C6u, r->a[0]);                /* 0x14F588 */
    } else {
        wr32(m, a4 + 0x00C6u, 0u);                     /* 0x14F58E */
    }
    r->a[7] += 4u;                                     /* 0x14F596 rts */
}

int Ea_159D2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t a0;
    uint16_t w;

    /* 0x159D2A..0x159D34 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 3u);
    wr16(m, a4 + 0x00DAu, (uint16_t)d0);               /* move.w d0,$da(a4) */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;            /* move.w d0,d2 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d4;            /* move.w d4,d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;            /* move.w d3,d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x159D3Cu);                        /* 0x159D36 jsr $bd5d8.l */
    s_0BD5D8(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    a0 = r->a[0];

    /* 0x159D3C sub.w $1bc6(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u));

    /* 0x159D40 cmp2.w $159e40(pc),d0 ; 0x159D46 bcc.w $159d62 (inside) */
    if (!cmp2_inside(m, 0x00159E40u, (uint16_t)d0)) {  /* outside */
        wr32(m, a4 + 0x001Cu, 0x00159808u);            /* 0x159D4A */
        a0 = a4 + 0x0034u;                             /* 0x159D52 */
        wr32(m, a4 + 0x0020u, a0);                     /* 0x159D56 */
        wr16(m, a4 + 0x0044u, 0u);                     /* 0x159D5A */
        goto tail;
    }

    /* 0x159D62 move.w d2,d5 ; 0x159D64 sub.w d0,d5 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - (uint16_t)d0);
    if ((int16_t)d5 >= 0x38) {                         /* 0x159D66 cmpi.w #$38,d5 ; blt */
        wr32(m, a4 + 0x001Cu, 0x00159808u);            /* 0x159D6E */
        a0 = a4 + 0x0034u;                             /* 0x159D76 */
        wr32(m, a4 + 0x0020u, a0);                     /* 0x159D7A */
        wr16(m, a4 + 0x0044u, 0u);                     /* 0x159D7E */
        goto tail;
    }

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);  /* 0x159D86 subq.w #1,d0 */
    wr16(m, a4 + 0x00D8u, (uint16_t)d0);               /* 0x159D88 */
    a0 = 0x00626200u;                                  /* 0x159D8C lea.l $626200.l,a0 */
    /* 0x159D92 move.w -$7ec0(a5),d1 ; 0x159D96 ext.l d1 ; 0x159D98 adda.l d1,a0 */
    d1 = sx16(rd16(m, a5 - 0x7EC0u));
    a0 += d1;

    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d0;            /* 0x159D9A move.w d0,d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 + 0x10u); /* 0x159D9C addi.w #$10,d3 */
    w = rd16(m, a0 + (uint32_t)(((int32_t)(int16_t)(uint16_t)d3) * 2));

    if (w != 0x0B0Bu && (w == 0xBBBBu || w == 0xCBFBu)) {  /* 0x159DAA/0x159DB4 */
        /* 0x159DC2 move.w d2,-(a7) ; move.w d0,-(a7) ; pea.l $626200.l */
        push_word(m, r, (uint16_t)d2);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x159DD2u);                    /* 0x159DCC jsr $150f1c.l */
        Ea_150F1C(m, r);
        r->a[7] += 8u;                                 /* 0x159DD2 lea $8(a7),a7 */

        /* 0x159DD6..0x159DE4 */
        push_word(m, r, 0x0B0Bu);
        push_word(m, r, (uint16_t)d2);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x159DEAu);                    /* jsr $150df0.l */
        Ea_150DF0(m, r);
        r->a[7] += 10u;                                /* 0x159DEA lea $a(a7),a7 */

        wr16(m, a5 + 0x4DC8u, 0xFFFFu);                /* 0x159DEE */
        wr16(m, a4 + 0x0056u, 0x3Cu);                  /* 0x159DF4 */
        goto tail;                                     /* 0x159DFA bra.w $159e18 */
    }

    /* 0x159DFE: 0x0B0B cell (0x159DA0) or anything else (0x159DBE bra) */
    wr16(m, a4 + 0x0056u, 0x3Cu);
    wr32(m, a4 + 0x001Cu, 0x00159808u);
    a0 = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, a0);
    wr16(m, a4 + 0x0044u, 0u);

tail:
    /* 0x159E18..0x159E36 */
    wr16(m, a4 + 0x00D6u, rd16(m, a5 + 0x1BC6u));
    wr32(m, a4 + 0x0064u, 0u);
    wr32(m, a4 + 0x0068u, 0u);
    wr32(m, a4 + 0x0090u, 0x00003100u);
    push_word(m, r, rd16(m, a4 + 0x004Au));
    push_word(m, r, rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x159E3Eu);                        /* 0x159E36 jsr $14f550.l */
    s_14F550(m, r);
    r->a[7] += 4u;                                     /* 0x159E3C addq.w #4,a7 */

    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[7] += 4u;                                     /* 0x159E3E rts */
    return 0;
}
