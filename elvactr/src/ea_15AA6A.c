/* ROM 0x15AA6A: sibling of 0x159626 - the same map-snap gate for the object
 * at A4, but re-arming script 0x159F9A instead of 0x158F7E (the two bodies
 * are byte-identical apart from that one immediate): when the global
 * A5+0x4DC8 gate is clear, probe the map twice at (+0x46,+0x4A-4) through the
 * strip lookups 0xBD642 / 0xBD5D8, subtract the camera origin A5+0x1BC6 and
 * require both results inside the ROM bounds {0,0xE8}; on success pin
 * +0xD8/+0xDA/+0xD6, optionally patch the character plane at 0x626200 (copy
 * 0x150F1C, fill 0x150DF0 with 0x0B0B and latch +0x4DC8), on failure (or a
 * non-0B0B cell) re-arm the script at +0x1C, then always seed
 * +0x64/+0x68/+0x90 and call 0x14F550 for the floor box.
 *
 *   15AA6A  tst.w A5+0x4DC8 ; bne 0x15AB86
 *   15AA72  clamp/probe path; bounds table: cmp2.w at 0x15AA90/0x15AAC8 reads
 *           the pair at 0x15ABC8 (0x0000, 0x00E8) - the d16 base is the
 *           displacement word itself.
 *   15ABA0  common tail (D6/origin, +0x64, +0x68, +0x90, jsr 0x14F550), rts.
 */
#include "ea_auto.h"

/* asr.w #n on a 16-bit value. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* cmp2.w (ea),Dn: C set ("bcs") when v is outside the signed pair {lo,hi}. */
static int cmp2_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD642: probe the strip table at A5+0x988 at (D0.w,D1.w); on a hit D0.w is
 * the cell key and A0 the row record, otherwise D0.w = 0x7FFF and A0 =
 * 0x0BD5AE. D1 is untouched, D2 is saved/restored as a word. */
static void Sub_0BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0 = r->d[0];
    uint16_t d0w, d2w;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD642 move.w d2,-(a7) */

    d0w = asr_w((uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD644..48 */
    d0 = set_word(d0, d0w);
    if (d0w >= rd16(m, a5 + 0x099Cu))              /* 0x0BD64A bcc 0xBD67C */
        goto fail;

    d2w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1); /* 0x0BD650..56 */
    if (d2w >= rd16(m, a5 + 0x099Eu))              /* 0x0BD658 bcc 0xBD67C */
        goto fail;

    a0 = rd32(m, a5 + 0x0988u);                    /* 0x0BD65E movea.l $988(a5),a0 */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x0BD662 */
    d0w = (uint16_t)(0u - d0w);                    /* 0x0BD666 neg.w */
    d0 = set_word(d0, d0w);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u); /* 0x0BD668 */
    a0 -= 4u;                                      /* 0x0BD66C subq.w #4,a0 */
    a0 += 4u;                                      /* 0x0BD66E addq.w #4,a0 */
    while ((int16_t)(uint16_t)r->d[1] > (int16_t)rd16(m, a0)) { /* 0x0BD670 bgt */
        a0 += 4u;                                  /* 0x0BD66E */
    }
    d0w = rd16(m, a0);                             /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */

    r->d[0] = set_word(d0, d0w);
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD67A rts */
    return;

fail:                                              /* 0x0BD67C */
    r->d[0] = set_word(d0, 0x7FFFu);
    r->a[0] = 0x000BD5AEu;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD688 rts */
}

/* 0x0BD5D8: same probe as 0x0BD642 but over the strip table at A5+0x984, with
 * a "<" row walk and D0.w = 0x8000 / A0 = 0x0BD5AE when the probe is off-map. */
static void Sub_0BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0 = r->d[0];
    uint16_t d0w, d2w;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD5D8 move.w d2,-(a7) */

    d0w = asr_w((uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD5DA..DE */
    d0 = set_word(d0, d0w);
    if (d0w >= rd16(m, a5 + 0x099Cu))              /* 0x0BD5E0 bcc 0xBD612 */
        goto fail;

    d2w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1); /* 0x0BD5E6..EC */
    if (d2w >= rd16(m, a5 + 0x099Eu))              /* 0x0BD5EE bcc 0xBD612 */
        goto fail;

    a0 = rd32(m, a5 + 0x0984u);                    /* 0x0BD5F4 movea.l $984(a5),a0 */
    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x0BD5F8 */
    d0w = (uint16_t)(0u - d0w);                    /* 0x0BD5FC neg.w */
    d0 = set_word(d0, d0w);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u - 2u); /* 0x0BD5FE */
    a0 -= 4u;                                      /* 0x0BD602 subq.w #4,a0 */
    a0 += 4u;                                      /* 0x0BD604 addq.w #4,a0 */
    while ((int16_t)(uint16_t)r->d[1] < (int16_t)rd16(m, a0)) { /* 0x0BD606 blt */
        a0 += 4u;                                  /* 0x0BD604 */
    }
    d0w = rd16(m, a0);                             /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD60C adda.w (a0),a0 */

    r->d[0] = set_word(d0, d0w);
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD610 rts */
    return;

fail:                                              /* 0x0BD612 */
    r->d[0] = set_word(d0, 0x8000u);
    r->a[0] = 0x000BD5AEu;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0BD61E rts */
}

/* 0x0BD516: sub-cell test at (D0.w,D1.w); returns 0/1 in D0.w (1 = the cell's
 * bit 7 is set, A0 left on that cell byte). Pops its jsr return address. */
static uint16_t Sub_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    uint32_t a0;
    uint16_t off;
    int bit;

    d0w = asr_w((uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)), 2); /* 0x0BD516..1A */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w >= rd16(m, a5 + 0x099Cu)) {            /* 0x0BD51C bcc 0xBD542 */
        r->d[0] = 0u;                              /* 0x0BD542 moveq #0,d0 */
        r->a[7] += 4u;
        return 0u;
    }

    d1w = asr_w((uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)), 1); /* 0x0BD522..26 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD528 bcc 0xBD542 */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0u;
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                    /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w * 2u); /* 0x0BD534 */
    r->a[0] = a0;

    /* 0x0BD538 bftst (a0){D0:1}: the extension word 0x0801 takes the bit
     * offset from data register D0 (the column index just computed), so the
     * tested bit is offset D0.w from the MSB of the byte at A0 (verified in
     * MAME: with D0.w = 0x19 only bit 0x40 of byte A0+3 flips the result). */
    off = (uint16_t)r->d[0];
    bit = (rd8(m, a0 + (uint32_t)(off >> 3)) & (uint8_t)(0x80u >> (off & 7u))) != 0;
    /* 0x0BD53C sne.b (0xFF when set) ; 0x0BD53E ext.w d0 -> 0xFFFF */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (bit ? 0xFFFFu : 0x0000u);
    r->a[7] += 4u;                                 /* 0x0BD540 rts */
    return (uint16_t)(bit ? 0xFFFFu : 0u);
}

/* 0x0BD546: 0x0BD516 on the map cell, else scan the D2+1 records at 0x41B81C
 * for one whose {+0x34/+0x3C} or {+0x24/+0x2C} cmp2 boxes hold the probe.
 * D0 becomes 1 / 2 (record in A0), or 0 when nothing matched; the early map
 * hit returns the probe value itself. Returns 1 when the ROM's `ble` after the
 * call would branch (i.e. the returned D0 word is <= 0), which is exactly the
 * paths that end in `moveq #0,d0`. */
static int Sub_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp, a0, a1, d2;
    uint16_t res, d2w;

    /* 0x0BD546 movem.w d0-d1,-(a7): d1 first, then d0 */
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x000BD54Cu);
    res = Sub_0BD516(m, r);                        /* 0x0BD54A bsr 0xBD516 */

    /* 0x0BD54C movem.w (a7)+,d0-d1: loading a data register sign-extends. */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;

    if (res != 0u) {                               /* 0x0BD550 bne 0xBD59C */
        r->a[7] += 4u;     /* rts: N=1 from ext.w -> the caller's ble is taken */
        return 1;
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {         /* 0x0BD552 tst.w / 0x0BD558 bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): a1 first, then d2 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    sp = r->a[7];

    d2 = set_word(r->d[2], rd16(m, 0x41B818u));    /* 0x0BD55E move.w $41b818.l,d2 */
    d2w = (uint16_t)d2;
    a1 = 0x0041B81Cu;                              /* 0x0BD564 lea $41b81c.l,a1 */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;

        if (!cmp2_outside(m, a0 + 0x0034u, (uint16_t)r->d[0])) { /* 0x0BD56C bcs */
            if (!cmp2_outside(m, a0 + 0x003Cu, (uint16_t)r->d[1])) { /* 0x0BD574 */
                r->d[0] = 1u;                      /* 0x0BD5AA moveq #1,d0 */
                goto restore;
            }
        }

        if (rd32(m, a0 + 0x0024u) != 0u) {         /* 0x0BD57C tst.l / 0x0BD580 beq */
            if (!cmp2_outside(m, a0 + 0x0024u, (uint16_t)r->d[0])) { /* 0x0BD582 */
                if (!cmp2_outside(m, a0 + 0x002Cu, (uint16_t)r->d[1])) { /* 0x0BD58A */
                    r->d[0] = 2u;                  /* 0x0BD5A2 moveq #2,d0 */
                    goto restore;
                }
            }
        }

        d2w = (uint16_t)(d2w - 1u);                /* 0x0BD592 dbra d2,0xBD56A */
        if (d2w == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                  /* 0x0BD59A moveq #0,d0 */

restore:                                           /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, sp);
    r->a[1] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->a[7] += 4u;                                 /* rts */
    return (uint16_t)r->d[0] == 0u ? 1 : 0;        /* the ROM's ble after the call */
}

/* 0x14F550: refresh the floor box at A4+0xBC..+0xC4 from 0x0BD9F2, then look
 * up the object standing at (+0x46,+0x4A) with 0x0BD546 and store its record
 * (or 0) at +0xC6. Called with two word arguments on the stack, which it
 * ignores; pops its own jsr return address. */
static void Sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int le;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);
    Ea_0BD9F2(m, r);                               /* 0x14F558 jsr 0xBD9F2 */

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);       /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0]));        /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 2u));   /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 4u));   /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 6u));   /* 0x14F572 */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x14F57A */
    push_long(m, r, 0x0014F584u);
    le = Sub_0BD546(m, r);                          /* 0x14F57E jsr 0xBD546 */

    if (le)                                         /* 0x14F584 ble 0x14F58E */
        wr32(m, a4 + 0x00C6u, 0u);                  /* 0x14F58E */
    else
        wr32(m, a4 + 0x00C6u, r->a[0]);             /* 0x14F588 move.l a0,$c6(a4) */
    r->a[7] += 4u;                                  /* 0x14F596 rts */
}

int Ea_15AA6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0;
    uint16_t cell;

    if (rd16(m, a5 + 0x4DC8u) != 0u)                /* 0x15AA6A tst.w / 0x15AA6E bne */
        goto L_15AB86;

    wr16(m, a4 + 0x00DCu, 0u);                      /* 0x15AA72 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x15AA78 */
    r->d[4] = set_word(r->d[4], (uint16_t)(rd16(m, a4 + 0x004Au) - 4u)); /* 0x15AA7C/3C */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x15AA82 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x15AA84 */
    push_long(m, r, 0x15AA8Cu);
    Sub_0BD642(m, r);                               /* 0x15AA86 jsr 0xBD642 */

    r->d[0] = set_word(r->d[0],                     /* 0x15AA8C sub.w $1bc6(a5),d0 */
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    if (cmp2_outside(m, 0x15ABC8u, (uint16_t)r->d[0])) /* 0x15AA90 / 0x15AA96 bcc */
        goto L_15AA9A;
    goto L_15AAB2;

L_15AA9A:                                           /* 0x15AA9A */
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);
    wr16(m, a4 + 0x0044u, 0u);
    goto L_15ABA0;

L_15AAB2:                                           /* 0x15AAB2 addq.w #3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 3u));
    wr16(m, a4 + 0x00DAu, (uint16_t)r->d[0]);       /* 0x15AAB4 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x15AAB8 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]); /* 0x15AABA */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x15AABC */
    push_long(m, r, 0x15AAC4u);
    Sub_0BD5D8(m, r);                               /* 0x15AABE jsr 0xBD5D8 */

    r->d[0] = set_word(r->d[0],                     /* 0x15AAC4 sub.w $1bc6(a5),d0 */
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    if (cmp2_outside(m, 0x15ABC8u, (uint16_t)r->d[0])) /* 0x15AAC8 / 0x15AACE bcc */
        goto L_15AAD2;
    goto L_15AAEA;

L_15AAD2:                                           /* 0x15AAD2 */
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);
    wr16(m, a4 + 0x0044u, 0u);
    goto L_15ABA0;

L_15AAEA:                                           /* 0x15AAEA */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]));
    if ((int16_t)(uint16_t)r->d[5] >= 0x38)         /* 0x15AAEE blt 0x15AB0E */
        goto L_15AAF6;
    goto L_15AB0E;

L_15AAF6:                                           /* 0x15AAF6 */
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);
    wr16(m, a4 + 0x0044u, 0u);
    goto L_15ABA0;

L_15AB0E:                                           /* 0x15AB0E subq.w #1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
    wr16(m, a4 + 0x00D8u, (uint16_t)r->d[0]);       /* 0x15AB10 */
    a0 = 0x00626200u;                               /* 0x15AB14 lea $626200.l,a0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7EC0u)); /* 0x15AB1A */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x15AB1E ext.l d1 */
    a0 += r->d[1];                                  /* 0x15AB20 adda.l d1,a0 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[0] + 0x10u)); /* 0x15AB22/0x15AB24 */
    cell = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 2u); /* 0x15AB28 */
    if (cell == 0x0B0Bu)                            /* 0x15AB2E beq 0x15AB86 */
        goto L_15AB86;
    if (cell == 0xBBBBu || cell == 0xCBFBu)         /* 0x15AB32 / 0x15AB3C */
        goto L_15AB4A;
    goto L_15AB86;                                  /* 0x15AB46 bra 0x15AB86 */

L_15AB4A:                                           /* 0x15AB4A */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00626200u);                   /* 0x15AB4E pea */
    push_long(m, r, 0x15AB5Au);
    Ea_150F1C(m, r);                                /* 0x15AB54 jsr 0x150F1C */
    r->a[7] += 8u;                                  /* 0x15AB5A lea 8(a7),a7 */

    push_word(m, r, 0x0B0Bu);                       /* 0x15AB5E */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00626200u);                   /* 0x15AB66 pea */
    push_long(m, r, 0x15AB72u);
    Ea_150DF0(m, r);                                /* 0x15AB6C jsr 0x150DF0 */
    r->a[7] += 10u;                                 /* 0x15AB72 lea 0xa(a7),a7 */

    wr16(m, a5 + 0x4DC8u, 0xFFFFu);                 /* 0x15AB76 */
    wr16(m, a4 + 0x0056u, 0x003Cu);                 /* 0x15AB7C */
    goto L_15ABA0;

L_15AB86:                                           /* 0x15AB86 */
    wr16(m, a4 + 0x0056u, 0x003Cu);
    wr32(m, a4 + 0x001Cu, 0x00159F9Au);
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);
    wr16(m, a4 + 0x0044u, 0u);

L_15ABA0:                                           /* 0x15ABA0 */
    wr16(m, a4 + 0x00D6u, rd16(m, a5 + 0x1BC6u));
    wr32(m, a4 + 0x0064u, 0u);
    wr32(m, a4 + 0x0068u, 0u);
    wr32(m, a4 + 0x0090u, 0x00003100u);

    push_word(m, r, rd16(m, a4 + 0x004Au));         /* 0x15ABB6 */
    push_word(m, r, rd16(m, a4 + 0x0046u));         /* 0x15ABBA */
    push_long(m, r, 0x15ABC4u);
    Sub_14F550(m, r);                               /* 0x15ABBE jsr 0x14F550 */
    r->a[7] += 4u;                                  /* 0x15ABC4 addq.w #4,a7 */
    r->a[7] += 4u;                                  /* 0x15ABC6 rts */
    return 0;
}
