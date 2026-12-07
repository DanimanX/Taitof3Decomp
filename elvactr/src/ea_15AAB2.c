/* ROM 0x15AAB2: step of the floor/lift actor at A4. The tile row index it
 * holds (D0.w + 3) goes to A4+0xDA and to D2.w; the map probe 0x0BD5D8 at
 * (D3.w, D4.w) returns the floor key, and the key minus the camera y
 * (A5+0x1BC6) decides:
 *   0x15AAC8 cmp2.w {0x0000,0x00E8} -> C set (out of the window): 0x15AAEA,
 *           in the window: restart the actor script at 0x15AAD2
 *   0x15AAEA D5 = D2 - key ; cmp #0x38 -> restart when D5 >= 0x38
 *   0x15AB0E otherwise probe the row's tile word at 0x626200+(A5-0x7EC0) and
 *           take the 0x0B0B / 0xBBBB / 0xCBFB arms.
 * Every arm joins at 0x15ABA0: refresh the A4+0xD6/+0x64/+0x68/+0x90 fields
 * and the ground box through 0x14F550 at (A4+0x46, A4+0x4A).
 *
 *   15AAB2  addq.w #3,d0 ; move.w d0,$da(a4) ; d2 = d0.w
 *   15AABA  d1 = d4.w ; d0 = d3.w ; jsr 0x0BD5D8
 *   15AAC4  d0.w -= A5+0x1BC6 ; cmp2.w {0,0xE8},d0 ; bcc.w 0x15AAEA
 *   15ABA0  ... ; jsr 0x14F550 ; addq.w #4,a7 ; rts
 */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD5D8: map probe through the strip table at A5+0x984. Column
 * (D0.w - A5+0x998) asr 2 and row (D1.w - A5+0x99A) asr 1 pick the strip's
 * row list, then the first bucket whose top word is <= D1.w gives the key in
 * D0.w and its record in A0. Off the strip map: D0.w = 0x8000, A0 = 0x0BD5AE.
 * D2.w is saved and restored with move.w; only the low words change.
 *
 *   0BD5D8  move.w d2,-(a7) ; d0.w -= A5+0x998 ; asr.w #2
 *   0BD5E0  cmp.w A5+0x99C ; bcc 0x0BD612
 *   0BD5E6  d2 = d1.w ; d2.w -= A5+0x99A ; asr.w #1 ; cmp.w A5+0x99E
 *   0BD5F2  bcc 0x0BD612
 *   0BD5F4  a0 = (A5+0x984).l
 *   0BD5F8  d0.w = (a0,column*2) ; neg.w ; a0 += -2(a0,key*2) ; subq.w #4
 *   0BD604  addq.w #4,a0 ; cmp.w (a0),d1 ; blt 0x0BD604
 *   0BD60A  d0.w = (a0)+ ; a0 += (a0).w ; (a7)+ -> d2.w ; rts
 *   0BD612  d0.w = 0x8000 ; a0 = 0x0BD5AE ; (a7)+ -> d2.w ; rts */
static void s_BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 2u;                                   /* 0x0BD5D8 move.w d2,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[2]);

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], asr_w((uint16_t)r->d[0], 2));   /* 0x0BD5DE */
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x099Cu))             /* 0x0BD5E0 bcc */
        goto off;

    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);       /* 0x0BD5E6 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x099Au)));
    r->d[2] = set_word(r->d[2], asr_w((uint16_t)r->d[2], 1));   /* 0x0BD5EC */
    if ((uint16_t)r->d[2] >= rd16(m, a5 + 0x099Eu))             /* 0x0BD5EE bcc */
        goto off;

    r->a[0] = rd32(m, a5 + 0x0984u);                      /* 0x0BD5F4 */
    /* 0x0BD5F8/0x0BD5FC: key = (a0, column*2), then neg.w and -2(a0,key*2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + sx16((uint16_t)r->d[0]) * 2u));
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));
    r->a[0] += sx16(rd16(m, r->a[0] + sx16((uint16_t)r->d[0]) * 2u - 2u));
    r->a[0] -= 4u;                                        /* 0x0BD602 subq.w #4 */
    do {
        r->a[0] += 4u;                                    /* 0x0BD604 addq.w #4 */
    } while ((int16_t)(uint16_t)r->d[1] < (int16_t)rd16(m, r->a[0])); /* 0x0BD608 blt */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));         /* 0x0BD60A move.w (a0)+,d0 */
    r->a[0] += 2u;
    r->a[0] += sx16(rd16(m, r->a[0]));                     /* 0x0BD60C adda.w (a0),a0 */
    goto done;

off:                                                      /* 0x0BD612 */
    r->d[0] = set_word(r->d[0], 0x8000u);
    r->a[0] = 0x000BD5AEu;
done:                                                     /* 0x0BD60E move.w (a7)+,d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] = sp + 4u;                                    /* 0x0BD610 rts */
}

/* ROM 0x0BD516: solid-tile test at (D0.w, D1.w) through A5+0x994. Off the
 * strip map D0 = 0 (Z set); otherwise A0 = A5+0x994 entry + signed row word and
 * D0.w becomes 0xFFFF when bit 7 of the map byte is set, 0 otherwise. */
static int s_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, asr_w((uint16_t)d0, 2));            /* 0x0BD516/0x0BD51A */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {          /* 0x0BD51C bcc */
        r->d[0] = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        return 1;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, asr_w((uint16_t)d1, 1));            /* 0x0BD522/0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {          /* 0x0BD528 bcc */
        r->d[0] = 0u;
        return 1;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;        /* 0x0BD52E ext.l d0 */
    r->d[1] = d1;

    a0 = rd32(m, a5 + 0x0994u);                           /* 0x0BD530 */
    a0 += sx16(rd16(m, a0 + sx16((uint16_t)d1) * 2u));    /* 0x0BD534 adda.w */
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    if ((EA_MAP_BIT(m, a0, d0)) != 0u) {
        r->d[0] = (d0 & 0xFFFF0000u) | 0xFFFFu;
        return 0;                                         /* Z clear */
    }
    r->d[0] = (d0 & 0xFFFF0000u) | 0x0000u;
    return 1;                                             /* Z set */
}

/* ROM 0x0BD546: D0 = 0 no hit, -1 the tile under the probe is solid, 1 a
 * 0x34/0x3C box hit and 2 a 0x24/0x2C box hit. The pushed D0/D1 words come
 * back through MOVEM.W, which sign-extends the loaded word over the whole
 * register (0x0BD54C). */
static int s_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t arg0 = (uint16_t)r->d[0], arg1 = (uint16_t)r->d[1];
    int z = s_BD516(m, r);
    uint16_t d2;
    uint32_t a1, a0;

    r->d[0] = (uint32_t)(int32_t)(int16_t)arg0;           /* 0x0BD54C movem.w */
    r->d[1] = (uint32_t)(int32_t)(int16_t)arg1;
    if (!z)                                               /* 0x0BD550 bne -> rts */
        return -1;

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {              /* 0x0BD552 bmi */
        r->d[0] = 0u;                                     /* 0x0BD59A moveq #0 */
        return 0;
    }
    d2 = rd16(m, 0x0041B818u);                            /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                     /* 0x0BD564 */
    for (;;) {
        a0 = rd32(m, a1);                                 /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        r->a[0] = a0;
        if (!outside(m, a0 + 0x34u, (uint16_t)r->d[0]) &&  /* 0x0BD56C bcs */
            !outside(m, a0 + 0x3Cu, (uint16_t)r->d[1])) {  /* 0x0BD574 bcc */
            r->d[0] = 1u;                                 /* 0x0BD5A6 moveq #1 */
            return 1;
        }
        if (rd32(m, a0 + 0x24u) != 0u) {                  /* 0x0BD57C tst.l */
            if (!outside(m, a0 + 0x24u, (uint16_t)r->d[0]) && /* 0x0BD582 bcs */
                !outside(m, a0 + 0x2Cu, (uint16_t)r->d[1])) { /* 0x0BD58A bcc */
                r->d[0] = 2u;                             /* 0x0BD59E moveq #2 */
                return 2;
            }
        }
        d2 = (uint16_t)(d2 - 1u);                         /* 0x0BD592 dbra d2 */
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                         /* 0x0BD59A moveq #0 */
    return 0;
}

/* ROM 0x14F550: refresh the ground box of the actor at A4. Probe the map at
 * (A4+0x46, A4+0x4A) with 0x0BD9F2, store the key at A4+0xBC and the record's
 * four words at A4+0xBE..0xC4, then run 0x0BD546 at (A4+0x46, key): it stores
 * the box pointer at A4+0xC6 only when it reports a hit. */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int hit;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));        /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));        /* 0x14F554 */
    push_long(m, r, 0x14F55Eu);                                /* 0x14F558 jsr */
    (void)Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);                  /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0u));              /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 2u));              /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 4u));              /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 6u));              /* 0x14F572 */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);            /* 0x14F578 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));        /* 0x14F57A */
    push_long(m, r, 0x14F584u);                                /* 0x14F57E jsr */
    hit = s_BD546(m, r);
    /* 0x14F584 ble.w reads the callee's flags: N for -1, Z for 0 */
    if (hit > 0)
        wr32(m, a4 + 0x00C6u, r->a[0]);                        /* 0x14F588 */
    else
        wr32(m, a4 + 0x00C6u, 0u);                             /* 0x14F58E */
    /* 0x14F596 rts: the return address is popped by the caller's push */
}

int Ea_15AAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d5;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 3u)); /* 0x15AAB2 */
    wr16(m, a4 + 0x00DAu, (uint16_t)r->d[0]);                 /* 0x15AAB4 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);           /* 0x15AAB8 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);           /* 0x15AABA */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);           /* 0x15AABC */

    push_long(m, r, 0x15AAC4u);                               /* 0x15AABE jsr */
    s_BD5D8(m, r);

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    /* 0x15AAC8 cmp2.w {0x0000,0x00E8},d0 ; 0x15AACE bcc.w $15aaea: C is set when
     * the key is OUTSIDE the window, so only an out-of-window key falls through
     * to 0x15AAD2. */
    if (outside(m, 0x15ABC8u, (uint16_t)r->d[0]))
        goto restart;                                         /* 0x15AAD2 */

    d5 = (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]);   /* 0x15AAEA */
    r->d[5] = set_word(r->d[5], d5);
    if ((int16_t)d5 >= 0x0038)                                /* 0x15AAEE cmpi */
        goto restart;                                         /* 0x15AAF6 block */

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x15AB0E */
    wr16(m, a4 + 0x00D8u, (uint16_t)r->d[0]);                 /* 0x15AB10 */
    r->a[0] = 0x00626200u;                                    /* 0x15AB14 lea */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7EC0u));       /* 0x15AB1A */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];  /* 0x15AB1E ext.l */
    r->a[0] += r->d[1];                                       /* 0x15AB20 adda.l */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);           /* 0x15AB22 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x10u)); /* 0x15AB24 */
    {
        uint32_t ea = r->a[0] + sx16((uint16_t)r->d[3]) * 2u;

        if (rd16(m, ea) == 0x0B0Bu)                           /* 0x15AB28 beq.w */
            goto plain;                                       /* 0x15AB86 */
        if (rd16(m, ea) != 0xBBBBu && rd16(m, ea) != 0xCBFBu) /* 0x15AB32/0x15AB3C */
            goto plain;                                       /* 0x15AB46 */
    }

    push_word(m, r, (uint16_t)r->d[2]);                       /* 0x15AB4A */
    push_word(m, r, (uint16_t)r->d[0]);                       /* 0x15AB4C */
    push_long(m, r, 0x00626200u);                             /* 0x15AB4E pea.l */
    push_long(m, r, 0x15AB5Au);                               /* 0x15AB54 jsr 0x150F1C */
    (void)Ea_150F1C(m, r);
    r->a[7] += 8u;                                            /* 0x15AB5A lea $8(a7) */

    push_word(m, r, 0x0B0Bu);                                 /* 0x15AB5E */
    push_word(m, r, (uint16_t)r->d[2]);                       /* 0x15AB62 */
    push_word(m, r, (uint16_t)r->d[0]);                       /* 0x15AB64 */
    push_long(m, r, 0x00626200u);                             /* 0x15AB66 pea.l */
    push_long(m, r, 0x15AB72u);                               /* 0x15AB6C jsr 0x150DF0 */
    (void)Ea_150DF0(m, r);
    r->a[7] += 10u;                                           /* 0x15AB72 lea $a(a7) */

    wr16(m, a5 + 0x4DC8u, 0xFFFFu);                           /* 0x15AB76 */
    wr16(m, a4 + 0x0056u, 0x003Cu);                           /* 0x15AB7C */
    goto arm;                                                 /* 0x15AB82 bra.w */

restart:                                                      /* 0x15AAD2 / 0x15AAF6 */
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);                       /* 0x15AAD2 */
    r->a[0] = a4 + 0x0034u;                                   /* 0x15AADA lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                           /* 0x15AADE */
    wr16(m, a4 + 0x0044u, 0u);                                /* 0x15AAE2 clr.w */
    goto arm;                                                 /* 0x15AAE6 bra.w */

plain:                                                        /* 0x15AB86 */
    wr16(m, a4 + 0x0056u, 0x003Cu);                           /* 0x15AB86 */
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);                       /* 0x15AB8C */
    r->a[0] = a4 + 0x0034u;                                   /* 0x15AB94 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                           /* 0x15AB98 */
    wr16(m, a4 + 0x0044u, 0u);                                /* 0x15AB9C clr.w */

arm:                                                          /* 0x15ABA0 */
    wr16(m, a4 + 0x00D6u, rd16(m, a5 + 0x1BC6u));             /* 0x15ABA0 */
    wr32(m, a4 + 0x0064u, 0u);                                /* 0x15ABA6 */
    wr32(m, a4 + 0x0068u, 0u);                                /* 0x15ABAA */
    wr32(m, a4 + 0x0090u, 0x00003100u);                       /* 0x15ABAE */

    push_word(m, r, rd16(m, a4 + 0x004Au));                   /* 0x15ABB6 */
    push_word(m, r, rd16(m, a4 + 0x0046u));                   /* 0x15ABBA */
    push_long(m, r, 0x15ABC4u);                               /* 0x15ABBE jsr */
    s_14F550(m, r);
    r->a[7] += 4u;                                            /* 0x15ABC4 addq.w #4,a7 */
    r->a[7] = sp + 4u;                                        /* 0x15ABC6 rts */
    return 0;
}
