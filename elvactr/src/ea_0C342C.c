/* ROM 0x0C342C: one frame of the actor task at A4. It refreshes the animation
 * corners (0x0BFA96), the per-object easing (0x0C0196 -> 0x0C019E when the
 * A4+0x7E arming word is clear), and unless the A4+0x848 word is set the three
 * motion blocks (0x0C07D6 platform push-out, 0x0C177A, 0x0C0E92). Then the
 * sprite/effect spawns (0x0C1B00, 0x0C1B68), the camera block (0x0C2062) and -
 * while the global A5+0x1BEE flag is clear - the walk probe 0x0C216E or, when
 * it reports "blocked", the contact probe 0x0C20D6. A clear answer runs the
 * mode/script record switch (0x0C2216 / 0x0C2204, 0x0C38F0) and tail-jumps
 * into the script record's code pointer. Every frame ends with the HUD/sprite
 * refresh 0x0C2416, the script hook 0x0C2706 and the floor-contact sound
 * 0x0C24D4. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

static int16_t s16(uint32_t v)
{
    return (int16_t)(uint16_t)v;
}

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BFA46: packed signed-byte cell offset of side `side` from the template
 * `tbl` (+0xA + side*2, high byte = x, low byte = y), x mirrored inside the
 * sprite cell when the attribute word is non-zero. The ROM saves D0-D2/A0 and
 * returns the pair through the two words of the template argument. */
static void bfa46_xy(const f3mem_t *m, uint32_t tbl, uint16_t side, uint16_t attr,
                     uint16_t *xp, uint16_t *yp)
{
    uint32_t d0 = 0u, d1 = 0u, d2 = side;

    if ((int16_t)side >= 0) {
        if (side <= 3u && attr != 0u)                /* 0x0BFA58 cmpi #3 ; bhi */
            d2 = (uint16_t)(side ^ 1u);              /* 0x0BFA64 eori.w #1,d2 */
        d1 = rd16(m, tbl + 0x000Au + (uint32_t)(int16_t)d2 * 2u); /* 0x0BFA68 */
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)((d1 >> 8) & 0xFFu); /* 0x0BFA6C */
        d1 = (uint32_t)(int32_t)(int16_t)(int8_t)(d1 & 0xFFu);        /* 0x0BFA70 */
    }
    if (attr != 0u) {                                /* 0x0BFA72 tst.w */
        uint32_t t;

        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - (uint16_t)d0); /* neg.w */
        t = rd16(m, rd32(m, tbl) + 2u);              /* 0x0BFA7A memory indirect */
        t = (uint16_t)((t + 1u) << 4);
        t = (uint16_t)(t - 1u);
        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)d0 + (uint16_t)t);
    }
    *xp = w_of(d0);
    *yp = w_of(d1);
}

/* CMP2.w: 1 when Dn is outside the SIGNED, inclusive {lo.w, hi.w} pair. */
static int outside_bounds(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static int cmp2_inside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    return !outside_bounds(m, ea, v);
}

/* 0x0BD516: probe one tile; D0.b = 0xFF when bit 7 of the tile byte is set.
 * Returns 1 when the last operation left Z clear (the caller's `bne`). */
static int h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *pd0, uint32_t *pd1,
                   uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;
    uint16_t v;

    v = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    d0 = set_word(d0, asr16(v, 2));                  /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {     /* 0x0BD51C bcc */
        *pd0 = 0u; *pd1 = d1; *pa0 = a0;             /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    v = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    d1 = set_word(d1, asr16(v, 1));                  /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {     /* 0x0BD52C bcc */
        *pd0 = 0u; *pd1 = d1; *pa0 = a0;
        return 0;
    }
    d0 = (uint32_t)(int32_t)s16(d0);                 /* 0x0BD52E ext.l */
    a0 = rd32(m, a5 + 0x0994u);                      /* 0x0BD530 */
    a0 += (uint32_t)(int32_t)s16(d1) * 2u;           /* 0x0BD534 adda.w (a0,d1.w*2) */
    d0 = set_word(d0, (uint16_t)((rd8(m, a0) & 0x80u) ? 0xFFFFu : 0u)); /* 0x0BD538 */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
    return (uint16_t)d0 != 0u;
}

/* 0x0BD546: tile probe, then the 0x41B81C object list; D0.w = 0 when clear,
 * 1/2 when a box is hit (the caller's `bpl`/`ble` tests the word). */
static int h_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                   uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2];
    uint32_t a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, w_of(d0));
    wr16(m, r->a[7] + 2u, w_of(d1));
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = h_BD516(m, a5, &d0, &d1, &a0);
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);       /* 0x0BD54C movem.w (a7)+ */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    *pd0 = d0;
    *pd1 = d1;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        *pa0 = a0;
        r->a[7] += 4u;                               /* rts */
        return 2;
    }
    *pa0 = a0;
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, d2);
    d2 = set_word(d2, rd16(m, 0x41B818u));           /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    d2w = w_of(d2);
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (cmp2_inside(m, a0 + 0x0034u, w_of(d0))
            && cmp2_inside(m, a0 + 0x003Cu, w_of(d1))) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        if (rd32(m, a0 + 0x0024u) != 0u               /* 0x0BD57C */
            && cmp2_inside(m, a0 + 0x0024u, w_of(d0))
            && cmp2_inside(m, a0 + 0x002Cu, w_of(d1))) {
            res = 2;                                 /* 0x0BD58A bcc 0x0BD59E */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;                                   /* 0x0BD596 */
    }
    a1 = rd32(m, r->a[7] + 4u);                      /* movem.l (a7)+,d2/a1 */
    d2 = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pa0 = a0;                                       /* the last record scanned */
    if (res == 0) {
        *pd0 = 0u;                                   /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    *pd0 = (uint32_t)res;                            /* 0x0BD5A2/0x0BD5AA moveq */
    r->a[7] += 4u;
    return 1;
}

/* 0x0BD8A4 (D3 = 0): tile map A5+0x98C, then the 0x41B81C object list;
 * D2-D4/A1-A2 are saved, so D0.w and A0 are the only outputs. */
static uint16_t h_bd8a4(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD8AA */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - rd16(m, a5 + 0x0998u));        /* 0BD8AC */
    d4 = asr16(d4, 2);                                  /* 0BD8B2 */
    if (d4 >= rd16(m, a5 + 0x099Cu))                    /* 0BD8B4 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - rd16(m, a5 + 0x099Au));        /* 0BD8BA */
    d4 = asr16(d4, 1);                                  /* 0BD8C0 */
    if (d4 >= rd16(m, a5 + 0x099Eu))                    /* 0BD8C2 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x098Cu);                         /* 0BD8C8 */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)s16(d4) * 2u); /* 0BD8F6 */
    d4 = (uint16_t)(0u - d4);                           /* 0BD8FA neg.w */
    a0 += (uint32_t)(int32_t)s16(d4) * 2u - 2u;         /* 0BD8FC adda.w -2(a0,d4.w*2) */
    a0 -= 4u;                                           /* 0BD900 subq.w #4,a0 */
    goto scan;

oob:
    d0 = 0x8000u;                                       /* 0BD896 */
    a0 = 0x000BD5AEu;                                   /* 0BD89A */
    goto objects;
scan:
    a0 += 4u;                                           /* 0BD902 */
    while (s16(d1) < s16(rd16(m, a0)))                  /* 0BD904 blt */
        a0 += 4u;
    d0 = rd16(m, a0);                                   /* 0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)s16(rd16(m, a0));          /* 0BD90A adda.w (a0),a0 */

objects:
    a2 = 0x0041B81Cu;                                   /* 0BD90C */
    if (s16(rd16(m, 0x41B818u)) >= 0) {                 /* 0BD916/0BD91C bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                           /* 0BD920 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                /* 0BD922 beq */
                && cmp2_inside(m, a1 + 0x2Cu, d2)
                && s16(d0) < s16(rd16(m, a1 + 0x26u))   /* 0BD930 bge */
                && s16(d1) >= s16(rd16(m, a1 + 0x26u))) { /* 0BD936 blt */
                d0 = rd16(m, a1 + 0x26u);               /* 0BD93C */
                a0 = a1 + 0x2Cu;                        /* 0BD940 */
            }
            if (cmp2_inside(m, a1 + 0x3Cu, d2)          /* 0BD944 */
                && s16(d0) < s16(rd16(m, a1 + 0x36u))   /* 0BD94C */
                && s16(d1) >= s16(rd16(m, a1 + 0x36u))) { /* 0BD952 */
                d0 = rd16(m, a1 + 0x36u);               /* 0BD958 */
                a0 = a1 + 0x3Cu;                        /* 0BD95C */
            }
            if ((uint16_t)--d3 == 0xFFFFu)              /* 0BD960 dbra */
                break;
        }
    }
    *a0_out = a0;                                       /* 0BD964 */
    return d0;
}

/* 0x0BD9C8 (D3 = 0): the same walk on the A5+0x990 map, mirrored, 0x7FFF. */
static uint16_t h_bd9c8(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1,
                        uint32_t *a0_out)
{
    uint16_t d2 = d0;                                   /* 0BD9CE */
    uint16_t d3, d4;
    uint32_t a0, a1, a2;

    d4 = (uint16_t)(d1 - rd16(m, a5 + 0x0998u));        /* 0BD9D0 */
    d4 = asr16(d4, 2);                                  /* 0BD9D6 */
    if (d4 >= rd16(m, a5 + 0x099Cu))                    /* 0BD9D8 bcc */
        goto oob;
    d4 = (uint16_t)(d0 - rd16(m, a5 + 0x099Au));        /* 0BD9DE */
    d4 = asr16(d4, 1);                                  /* 0BD9E4 */
    if (d4 >= rd16(m, a5 + 0x099Eu))                    /* 0BD9E6 bcc */
        goto oob;

    a0 = rd32(m, a5 + 0x0990u);                         /* 0BD9EC */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)s16(d4) * 2u); /* 0BDA1A */
    d4 = (uint16_t)(0u - d4);                           /* 0BDA1E neg.w */
    a0 += (uint32_t)(int32_t)s16(d4) * 2u - 2u;         /* 0BDA20 */
    a0 -= 4u;                                           /* 0BDA24 */
    goto scan;

oob:
    d0 = 0x7FFFu;                                       /* 0BD9BC */
    a0 = 0x000BD5AEu;                                   /* 0BD9C0 */
    goto objects;
scan:
    a0 += 4u;                                           /* 0BDA26 */
    while (s16(d1) > s16(rd16(m, a0)))                  /* 0BDA28 bgt */
        a0 += 4u;
    d0 = rd16(m, a0);                                   /* 0BDA2C move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)s16(rd16(m, a0));          /* 0BDA2E adda.w (a0),a0 */

objects:
    a2 = 0x0041B81Cu;                                   /* 0BDA30 */
    if (s16(rd16(m, 0x41B818u)) >= 0) {                 /* 0BDA3A/0BDA40 bmi */
        d3 = rd16(m, 0x41B818u);
        for (;;) {
            a1 = rd32(m, a2);                           /* 0BDA44 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0                /* 0BDA46 beq */
                && cmp2_inside(m, a1 + 0x2Cu, d2)
                && s16(d0) > s16(rd16(m, a1 + 0x24u))   /* 0BDA54 ble */
                && s16(d1) <= s16(rd16(m, a1 + 0x24u))) { /* 0BDA5A bgt */
                d0 = rd16(m, a1 + 0x24u);               /* 0BDA60 */
                a0 = a1 + 0x2Cu;                        /* 0BDA64 */
            }
            if (cmp2_inside(m, a1 + 0x3Cu, d2)          /* 0BDA68 */
                && s16(d0) > s16(rd16(m, a1 + 0x34u))   /* 0BDA70 */
                && s16(d1) <= s16(rd16(m, a1 + 0x34u))) { /* 0BDA76 */
                d0 = rd16(m, a1 + 0x34u);               /* 0BDA7C */
                a0 = a1 + 0x3Cu;                        /* 0BDA80 */
            }
            if ((uint16_t)--d3 == 0xFFFFu)              /* 0BDA84 dbra */
                break;
        }
    }
    *a0_out = a0;                                       /* 0BDA88 */
    return d0;
}

/* 0x0BDE8C: 4-bit tile attribute of the cell at (D0.w,D1.w); A0 = the row. */
static void s_bde8c(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                    uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x09A6u)));
    d1 = set_word(d1, asr16(w_of(d1), 3));           /* 0x0BDE90 asr.w #3 */
    if (w_of(d1) >= rd16(m, a5 + 0x09AAu))           /* 0x0BDE96 bcc */
        goto zero;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x09A4u)));
    d0 = set_word(d0, asr16(w_of(d0), 3));
    if (w_of(d0) >= rd16(m, a5 + 0x09A8u))           /* 0x0BDEA2 bcc */
        goto zero;
    d0 = (uint32_t)(int32_t)s16(d0);                 /* 0x0BDEA4 ext.l */
    d0 <<= 2;                                        /* 0x0BDEA6 lsl.l #2 */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) + 4u * (uint32_t)(int32_t)s16(d1)); /* 0x0BDEA8 */
    d0 = (uint32_t)((rd8(m, a0 + (d0 >> 3)) >> (4u - (d0 & 7u))) & 0x0Fu); /* 0x0BDEAE */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;                                   /* 0x0BDEB2 rts */
    return;
zero:                                                /* 0x0BDEB4 moveq #0,d0 */
    *pd0 = 0u;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;                                   /* 0x0BDEB6 rts */
}
#include "ea_auto.h"

static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 */
        if ((int16_t)d0 < 0) {                     /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);       /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720 asr.w #8 ; add.w */
        } else {
            d0 = vol;                              /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 */
        if ((int16_t)d0 > 0) {                     /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 neg.w */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
}

/* One 0x2E8C command block: the first byte of the ROM's leading word is the
 * count, the rest is the payload; 0x2E8C copies count bytes into the DPRAM
 * ring at 0xC00000+D1. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                          uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                             /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* ROM 0x002F3A: queue sound id (the word argument at 4(SP)) into the 1 KiB
 * DPRAM ring at 0xC00000. The record table at A5-0x7EB4 gives the sound
 * record; its first byte selects one of five handlers at 0x2F84 (+0x0A,
 * +0xA0, +0xF6, +0x19A, +0x1B0), which push command blocks through 0x2E8C
 * and write the per-voice shadow bytes at A5-0x7EAC/A5-0x6152. The ring index
 * at 0xC00480 becomes the new index doubled. Returns -1 for a handler this
 * file does not have. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7), highest register first so that
     * D0 lands at SP+0 for the restore below. */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                 /* 0x002F44 move.w 0x1c(a7),d0 */
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;             /* 0x002F54 lea.l $c00000.l,a1 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                 /* 0x002F68 moveq/move.b (a0)+ */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                              /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {            /* 0x002F92 bmi 0x2fd0 */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FA6Cu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                snd_vol(m, r);               /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0012FCA6u, 4u, b);   /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FDE8u, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                snd_vol(m, r);               /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0013000Cu, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x0013001Eu, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x0013030Eu, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            snd_vol(m, r);                   /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0013033Eu, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x00130340u, 4u, b);       /* 0x003066 */
            break;
        }
        case 0x00F6u:                              /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);      /* 0x00307C subi.w #1 */
            d0 = (uint16_t)(d0 << 3);              /* 0x003082 asl.w #3 */
            d0 = (uint16_t)(d0 + rd8(m, a0 + 2u)); /* 0x003084 add.b $2(a0),d0 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2);
            tbl1 = a5 - 0x6171u + (uint32_t)d0;
            if (rd16(m, tbl2) != 0u) {             /* 0x003094 tst.w */
                uint8_t v = rd8(m, tbl1);
                if (v != 0u) {                     /* 0x00309C beq */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x0013035Eu, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x00130374u, 6u, b);   /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            snd_vol(m, r);                   /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x001303A6u, 6u, b);   /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));         /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                        /* 0x003112 bne / 0x003114 */
                    v = 1;
                if (v > 0)                         /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);    /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);        /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                              /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);     /* 0x003120 move.b (a0)+,d0 */
            uint16_t d1v = d1;
            a0 += 1u;
            for (;;) {                             /* 0x003124..0x00312E dbra */
                wr8(m, a1 + d1v, rd8(m, a0));
                a0 += 1u;
                d1v = (uint16_t)((d1v + 1u) & 0x03FFu);
                n = (uint16_t)(n - 1u);
                if ((int16_t)n == -1)
                    break;
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], d1v);
            break;
        }
        case 0x01B0u:                              /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                               /* handler not decompiled */
            break;
        }

        /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1). The sound-side DPRAM is
         * 8 bits wide and drops A1, so this one word write also lands at
         * +0x482: the captured image holds the index twice. */
        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* the 24 saved + the word arg */
    return rc;
}


/* 0x0034A0: play sound id (word arg at 4(SP)) with the pitch byte at 7(SP) of
 * its ROM record; D0-D1/A0-A2 are saved. */
static void s_34a0(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    const uint16_t id = rd16(m, r->a[7] + 4u);       /* 0x0034A4 move.w $18(a7),d0 */
    const uint8_t pitch = rd8(m, r->a[7] + 7u);      /* 0x0034EC move.b $1b(a7) */
    const uint32_t d0s = r->d[0], d1s = r->d[1];
    const uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2];
    uint32_t a0, a1;
    uint16_t d0, d1;

    push_movem(m, r, 0x0703u);                       /* 0x0034A0 movem.l d0-d1/a0-a2 */
    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x0034A8 */
    a1 = 0x00C00000u;                                /* 0x0034D0 lea.l $c00000 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);      /* 0x0034D6/0x0034DA */

    a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)s16(id)); /* 0x0034AC */
    a0 += 1u;                                        /* 0x0034B0 adda.w #$1 */
    d0 = (uint16_t)((uint16_t)rd8(m, a0) - 1u);      /* 0x0034B4/0x0034B8 */
    d0 = (uint16_t)(d0 << 3);                        /* 0x0034BC asl.w #3 */
    d0 = (uint16_t)((d0 & 0xFF00u) |
                    (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* add.b $2(a0) */
    d0 = rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)s16(d0)); /* 0x0034C2 */
    if (d0 == 0u)                                    /* 0x0034C8 beq */
        goto restore;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))              /* 0x0034CA cmp.b $5(a0) */
        goto restore;
    wr16(m, a5 - 0x7E2Cu, 0x058Bu);                  /* 0x0034E0 */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                /* 0x0034E4 */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));           /* 0x0034E6 */
    wr8(m, a5 - 0x7E28u, pitch);                     /* 0x0034EA */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0034F2u);                      /* 0x0034EE bsr.w $2e8c */
    Ea_002E8C(m, r);
    d1 = (uint16_t)(w_of(r->d[1]) + w_of(r->d[1]));  /* 0x0034F2 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                        /* 0x0034F4 */

restore:                                             /* 0x0034F8 movem.l (a7)+ */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[7] += 24u;                                  /* 0x0034FC rts */
}

/* 0x0C3A08: claim one 0x20-byte record of the pool at A4+0x214; returns 1 when
 * the pool is exhausted (D0 = 0), 0 on success (D0 = 0xFF, A0 = the record). */
static int claim(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0, d1;
    uint32_t a0;

    r->a[7] = sp - 12u;                              /* 0x0C3A08 movem.l d0-d1/a1 */
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[0]);

    if ((int16_t)rd16(m, a4 + 0x014Cu) >= 15)        /* 0x0C3A1A cmpi #$f ; bge */
        goto fail;
    d0 = rd16(m, a4 + 0x0210u);                      /* 0x0C3A22 */
    a0 = a4 + 0x0214u;                               /* 0x0C3A26 */
    do {
        d0 = (uint16_t)((d0 + 1u) & 0x000Fu);        /* 0x0C3A2A/0x0C3A2C */
        d1 = (uint16_t)(d0 << 5);                    /* 0x0C3A30/0x0C3A32 */
    } while ((int8_t)rd8(m, a0 + d1) < 0);           /* 0x0C3A34 bmi */
    wr16(m, a4 + 0x0210u, d0);                       /* 0x0C3A3A */
    a0 += (uint32_t)(int32_t)(int16_t)d1;            /* 0x0C3A3E adda.w */
    r->a[0] = a0;
    wr16(m, a4 + 0x014Cu, (uint16_t)(rd16(m, a4 + 0x014Cu) + 1u)); /* 0x0C3A40 */
    wr16(m, a4 + 0x0108u, (uint16_t)(rd16(m, a4 + 0x0108u) + 1u)); /* 0x0C3A44 */
    wr16(m, a4 + 0x010Au, (uint16_t)(rd16(m, a4 + 0x010Au) + 1u)); /* 0x0C3A48 */
    d0 = rd16(m, a4 + 0x014Cu);                      /* 0x0C3A4C */
    wr32(m, a4 + 0x0150u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0); /* 0x0C3A50 */
    d0 = rd16(m, a4 + 0x0108u);                      /* 0x0C3A58 */
    wr32(m, a4 + 0x010Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0); /* 0x0C3A5C */
    wr8(m, a0 + 0x1Eu, 0xFFu);                       /* 0x0C3A64 st.b */
    wr8(m, a0 + 0x00u, 0xFFu);                       /* 0x0C3A68 st.b */
    wr8(m, a0 + 0x1Fu, 0x00u);                       /* 0x0C3A6A sf.b */
    wr16(m, a0 + 0x1Cu, 0u);                         /* 0x0C3A6E clr.w */
    wr32(m, a0 + 0x08u, 0x00008000u);                /* 0x0C3A72 */
    wr32(m, a0 + 0x0Cu, 0x00008000u);                /* 0x0C3A7C */
    d0 = 0x00FFu;                                    /* 0x0C3A80 moveq #$ff */
    goto restore;

fail:
    d0 = 0x0000u;                                    /* 0x0C3A88 moveq #$0 */

restore:
    r->a[1] = rd32(m, r->a[7] + 0u);                 /* 0x0C3A82 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                               /* rts */
    return d0 == 0u;
}

/* 0x0C3ADC: spawn the "+5 frame" effect record through 0x0BFA46 and point it at
 * 0x0C3EE0; D0-D2/A0 are the only outputs (0x0BFA46 restores D0-D2/A0). */
static void s_c3adc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d2, a0;
    uint16_t x, y;

    push_long(m, r, 0x0C3AE0u);                      /* 0x0C3ADC bsr $c3a08 */
    if (claim(m, r)) {                               /* 0x0C3AE0 beq 0x0C3B1C */
        r->a[7] += 4u;                               /* 0x0C3B1C rts */
        return;
    }
    d2 = set_word(r->d[2], rd16(m, a4 + 0x006Au));   /* 0x0C3AE2 move.w $6a(a4),d2 */
    r->d[2] = d2;
    bfa46_xy(m, rd32(m, a4 + 0x009Cu), 5u, w_of(d2), &x, &y); /* 0x0C3AE6..0x0C3AF0 */
    r->d[0] = set_word(r->d[0], x);                  /* 0x0C3AF6 move.w (a7)+,d0 */
    r->d[1] = set_word(r->d[1], y);                  /* 0x0C3AF8 move.w (a7)+,d1 */
    a0 = r->a[0];                                    /* the claimed record */
    r->d[0] = set_word(r->d[0], (uint16_t)(x + rd16(m, a4 + 0x00A0u))); /* 0x0C3AFC */
    r->d[1] = set_word(r->d[1], (uint16_t)(y + rd16(m, a4 + 0x00A4u))); /* 0x0C3B00 */
    wr16(m, a0 + 0x08u, w_of(r->d[0]));              /* 0x0C3B04 */
    wr16(m, a0 + 0x0Cu, w_of(r->d[1]));              /* 0x0C3B08 */
    wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));       /* 0x0C3B0C move.b d2 */
    wr8(m, a0 + 0x1Du, 0xFFu);                       /* 0x0C3B10 st.b */
    wr32(m, a0 + 0x04u, 0x000C3EE0u);                /* 0x0C3B14 */
    r->a[7] += 4u;                                   /* 0x0C3B1C rts */
}

/* 0x0C04A2: refresh the collision box A4+0x8E..0x94; D4 = the side value. */
static void s_c04a2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = w_of(r->d[0]), d1 = w_of(r->d[1]), d2 = w_of(r->d[2]);
    uint16_t d3 = w_of(r->d[3]), d4 = w_of(r->d[4]);
    uint32_t a0;
    uint16_t x, y;

    if (rd16(m, rd32(m, a4 + 0x072u) + 0x0Cu) != 0u) { /* 0x0C04A2 tst.w ([$72,a4],$c) */
        a0 = rd32(m, a4 + 0x009Cu) + 0x1Cu;          /* 0x0C04AC */
        d0 = (uint16_t)(int16_t)(int8_t)rd8(m, a0);        /* 0x0C04B4 */
        d1 = (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u);   /* 0x0C04B6 */
        d2 = (uint16_t)(int16_t)(int8_t)(rd16(m, a0 + 2u) & 0xFFu); /* 0x0C04BE */
        d0 = (uint16_t)(d0 + d1);                    /* 0x0C04C0 add.w d1,d0 */
        d0 = asr16(d0, 1);                           /* 0x0C04C2 asr.w #1 */
        if (rd16(m, a4 + 0x06Au) != 0u) {            /* 0x0C04C4 tst.w */
            a0 = rd32(m, rd32(m, a4 + 0x009Cu));     /* 0x0C04CA double load */
            d1 = (uint16_t)(rd16(m, a0 + 2u) + 1u);
            d1 = (uint16_t)(d1 << 4);
            d1 = (uint16_t)(d1 - 1u);
            d0 = (uint16_t)(0u - d0);
            d0 = (uint16_t)(d0 + d1);
        }
        wr16(m, a4 + 0x08Eu, d0);
        wr16(m, a4 + 0x090u, d2);
        wr16(m, a4 + 0x092u, d0);
        wr16(m, a4 + 0x094u, d2);
        goto out;
    }
    d3 = rd16(m, rd32(m, a4 + 0x009Cu) + 8u);        /* 0x0C04F0 */
    if (d3 <= 3u) {                                  /* 0x0C04F8 bhi */
        if (rd16(m, a4 + 0x06Au) != 0u)
            d3 = (uint16_t)(d3 ^ 1u);
    }
    bfa46_xy(m, rd32(m, a4 + 0x009Cu), d3, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = x;                                          /* 0x0C0518 */
    d1 = y;                                          /* 0x0C051A */
    d2 = rd16(m, a4 + 0x0E6u);                       /* 0x0C051E move.w $e6(a4),d2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = rd16(m, a4 + 0x0EEu);
    if ((int16_t)d0 < (int16_t)d2)
        d0 = d2;                                     /* 0x0C0530 move.w d2,d0 */
    d2 = rd16(m, a4 + 0x0E8u);                       /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = rd16(m, a4 + 0x0F0u);
    if ((int16_t)d0 > (int16_t)d2)
        d0 = d2;                                     /* 0x0C0544 */
    wr16(m, a4 + 0x08Eu, d0);
    wr16(m, a4 + 0x090u, d1);
    if (d4 <= 3u)                                    /* 0x0C054E bhi */
        d4 = (uint16_t)(d4 ^ 1u);
    bfa46_xy(m, rd32(m, a4 + 0x009Cu), d4, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = x;                                          /* 0x0C056A */
    d1 = y;
    d2 = rd16(m, a4 + 0x0E6u);
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = rd16(m, a4 + 0x0EEu);
    if ((int16_t)d0 < (int16_t)d2)
        d0 = d2;
    d2 = rd16(m, a4 + 0x0E8u);
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = rd16(m, a4 + 0x0F0u);
    if ((int16_t)d0 > (int16_t)d2)
        d0 = d2;
    wr16(m, a4 + 0x092u, d0);
    wr16(m, a4 + 0x094u, d1);

out:
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->a[7] += 4u;                                   /* 0x0C056E rts */
}

/* 0x0C2216 / 0x0C2204: switch the actor to the script record selected by the
 * A4+0x4E mode word (long table at 0x0C21EC or 0x0C21F8), copy the mode/cell
 * into A4+0xA8/0xAA, re-resolve the cell at A4+0xAE, then refresh the corner
 * pairs (0x0BFA96), the eased box (0x0C019E) and the collision box (0x0C04A2).
 * D0-D5/A0/A3 are saved and restored; the caller jumps into the returned
 * record's code pointer. */
static int s_c2216(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a3 = r->a[3];
    uint32_t a0, d0, d3, d4;
    uint16_t x, y;

    push_movem(m, r, 0x083Fu);                       /* 0x0C2216 movem.l d0-d5/a0/a3 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x004Eu));   /* 0x0C221A move.w $4e(a4),d0 */
    r->d[0] = d0;
    a0 = rd32(m, table + 4u * (uint32_t)(int32_t)s16(d0)); /* 0x0C221E */
    r->a[0] = a0;
    wr32(m, a4 + 0x0072u, a0);                       /* 0x0C2222 move.l a0,$72(a4) */

    /* 0x0C2226: re-arm from the selected record */
    wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x006Au));
    wr32(m, a4 + 0x00AAu, rd32(m, a4 + 0x009Cu));
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C2232 clr.w */
    wr16(m, a4 + 0x0080u, 0xFFFFu);                  /* 0x0C2236 */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 0x08u));      /* 0x0C223C move.l $8(a0) */
    a0 = rd32(m, rd32(m, a4 + 0x0072u));             /* 0x0C2242 movea.l ([$72,a4]),a0 */
    r->a[0] = a0;
    wr16(m, a4 + 0x007Eu, 0xFFFFu);                  /* 0x0C2248 */
    wr16(m, a4 + 0x0834u, 0u);                       /* 0x0C224E */
    wr16(m, a4 + 0x007Au, 0u);                       /* 0x0C2252 */
    d4 = 0u;                                         /* 0x0C2256 moveq #$0,d4 */
    d3 = w_of(r->d[3]);
    if ((int16_t)rd16(m, a3 + 0x0002u) < 0) {        /* 0x0C2258 tst.w ; bpl */
        /* 0x0C225E move.l/cmp.l $42(a4) compare equal by construction */
        d0 = rd32(m, rd32(m, a3 + 0x00AEu) + 0x0Cu); /* 0x0C2268 ([$ae,a3],$c) */
        d0 &= 0x00004000u;                           /* 0x0C2270 andi.l #$4000 */
        if (d0 != 0u) {                              /* 0x0C2276 beq */
            d4 = 0x00FFu;                            /* 0x0C2278 moveq #$ff */
            d3 = set_word(d3, rd16(m, a3 + 0x0082u)); /* 0x0C227A move.w $82(a3),d3 */
        }
    }
    wr16(m, a4 + 0x0082u, w_of(d3));                 /* 0x0C227E move.w d3,$82(a4) */
    d3 = (uint32_t)((int32_t)s16(d3) * 16);          /* 0x0C2282 muls.w #$10,d3 */
    r->d[3] = d3;
    a0 += (uint32_t)(int32_t)s16(d3);                /* 0x0C2286 adda.w d3,a0 */
    wr32(m, a4 + 0x00AEu, a0);                       /* 0x0C2288 */
    a0 = rd32(m, a0);                                /* 0x0C228C movea.l (a0),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x009Cu, a0);                       /* 0x0C228E */
    wr16(m, a4 + 0x0084u, rd16(m, a0 + 0x04u));      /* 0x0C2292 */
    if (w_of(d4) != 0u) {                            /* 0x0C2298 tst.w d4 ; beq */
        wr16(m, a4 + 0x0084u, rd16(m, a3 + 0x0084u)); /* 0x0C229C */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0004u)); /* 0x0C22A2 */
        if (w_of(d0) != rd16(m, a5 + 0x097Eu)) {     /* 0x0C22A6 cmp.w ; beq */
            wr16(m, a4 + 0x0084u, (uint16_t)(rd16(m, a4 + 0x0084u) + 1u)); /* 0x0C22AC */
        }
    }
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0C22B0 clr.w */
    d4 = 4u;                                         /* 0x0C22B4 moveq #$4,d4 */

    /* 0x0C22B6: the A4+0xAA copy, then A4+0x9C, then the +0xF4 height point */
    bfa46_xy(m, rd32(m, a4 + 0x00AAu), w_of(d4), rd16(m, a4 + 0x00A8u), &x, &y);
    r->d[0] = set_word(r->d[0], x);                  /* 0x0C22C6 move.w (a7)+,d0 */
    r->d[1] = set_word(r->d[1], y);                  /* 0x0C22C8 move.w (a7)+,d1 */
    bfa46_xy(m, rd32(m, a4 + 0x009Cu), w_of(d4), rd16(m, a4 + 0x006Au), &x, &y);
    r->d[2] = set_word(r->d[2], x);                  /* 0x0C22DC move.w (a7)+,d2 */
    r->d[3] = set_word(r->d[3], y);                  /* 0x0C22DE move.w (a7)+,d3 */
    r->d[0] = set_word(r->d[0], (uint16_t)(w_of(r->d[0]) - w_of(r->d[2]))); /* 0x0C22E2 */
    wr16(m, a4 + 0x00A0u, (uint16_t)(rd16(m, a4 + 0x00A0u) + w_of(r->d[0]))); /* 0x0C22E4 */
    d4 = 2u;                                         /* 0x0C22E8 moveq #$2,d4 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00F4u)); /* 0x0C22EA move.w $f4(a4),d1 */
    bfa46_xy(m, rd32(m, a4 + 0x009Cu), w_of(d4), rd16(m, a4 + 0x006Au), &x, &y);
    r->d[2] = set_word(r->d[2], x);                  /* 0x0C22FE */
    r->d[3] = set_word(r->d[3], y);                  /* 0x0C2300 */
    r->d[1] = set_word(r->d[1], (uint16_t)(w_of(r->d[1]) - w_of(r->d[3]))); /* 0x0C2304 */
    wr16(m, a4 + 0x00A4u, (uint16_t)(rd16(m, a4 + 0x00A4u) + w_of(r->d[1]))); /* 0x0C2306 */

    push_long(m, r, 0x0C230Eu);                      /* 0x0C230A bsr.w $bfa96 */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C2312u);                      /* 0x0C230E bsr.w $c019e */
    Ea_0C019E(m, r);
    push_long(m, r, 0x0C2316u);                      /* 0x0C2312 bsr.w $c04a2 */
    s_c04a2(m, r);
    r->d[0] = 0x000000FFu;                           /* 0x0C2316 moveq #$ff,d0 */

    /* 0x0C2318 movem.l (a7)+,d0-d5/a0/a3 ; 0x0C231C rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0C1B00: while the actor is alive (A4+0x80) and its script record has the
 * {12:1} flag, project the cell corner (0x0BFA46) and push A4+0xA0 onto the
 * strip-table row when the walk is blocked. */
static void h_c1b00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t script = rd32(m, a4 + 0x009Cu);
    uint32_t d0;
    uint16_t d2, d3;
    uint32_t a0 = 0u;
    uint16_t x, y;

    if (rd16(m, a4 + 0x0080u) == 0u) {               /* 0x0C1B00 tst.w ; beq */
        r->a[7] += 4u;
        return;
    }
    /* 0x0C1B06 bftst ([$9c,a4],$20){12:1}: bit 12 = bit 3 of the second byte */
    if ((rd8(m, script + 0x21u) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return;
    }
    bfa46_xy(m, script, 5u, rd16(m, a4 + 0x006Au), &x, &y); /* 0x0C1B12..0x0C1B1E */
    d2 = x;                                          /* 0x0C1B24 move.w (a7)+,d2 */
    d3 = y;                                          /* 0x0C1B26 move.w (a7)+,d3 */
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    d0 = set_word(r->d[0], rd16(m, a4 + 0x00A0u));   /* 0x0C1B2A move.w $a0(a4),d0 */
    r->d[0] = d0;
    d2 = (uint16_t)(d2 + w_of(d0));                  /* 0x0C1B2E add.w d0,d2 */
    d3 = (uint16_t)(d3 + rd16(m, a4 + 0x00A4u));     /* 0x0C1B30 add.w $a4(a4),d3 */
    d0 = set_word(d0, (uint16_t)(w_of(d0) + rd16(m, a4 + 0x00E2u))); /* 0x0C1B34 */
    r->d[0] = d0;

    if (rd16(m, a4 + 0x006Au) != 0u) {               /* 0x0C1B38 tst.w ; bne */
        /* 0x0C1B50: the A5+0x984 map, "keep going while above" walk */
        r->d[1] = set_word(r->d[1], w_of(d0));       /* 0x0C1B50 move.w d0,d1 */
        r->d[0] = set_word(d0, d3);                  /* 0x0C1B52 move.w d3,d0 */
        push_long(m, r, 0x0C1B5Au);                  /* 0x0C1B54 jsr $bd8a4.l */
        d0 = set_word(r->d[0], h_bd8a4(m, r->a[5], w_of(r->d[0]),
                                      w_of(r->d[1]), &a0));
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[7] += 4u;
        if ((int16_t)d2 > (int16_t)w_of(d0))         /* 0x0C1B5A cmp.w d0,d2 ; bgt */
            goto done;
        d0 = set_word(d0, (uint16_t)(w_of(d0) + 1u)); /* 0x0C1B5E addq.w #1 */
    } else {
        /* 0x0C1B3E: the A5+0x990 map */
        r->d[1] = set_word(r->d[1], w_of(d0));       /* 0x0C1B3E move.w d0,d1 */
        r->d[0] = set_word(d0, d3);                  /* 0x0C1B40 move.w d3,d0 */
        push_long(m, r, 0x0C1B48u);                  /* 0x0C1B42 jsr $bd9c8.l */
        d0 = set_word(r->d[0], h_bd9c8(m, r->a[5], w_of(r->d[0]),
                                      w_of(r->d[1]), &a0));
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[7] += 4u;
        if ((int16_t)d2 < (int16_t)w_of(d0))         /* 0x0C1B48 cmp.w d0,d2 ; blt */
            goto done;
        d0 = set_word(d0, (uint16_t)(w_of(d0) - 1u)); /* 0x0C1B4C subq.w #1 */
    }
    r->d[0] = d0;
    /* 0x0C1B60 sub.w d0,d2 ; 0x0C1B62 sub.w d2,$a0(a4) */
    d2 = (uint16_t)(d2 - w_of(d0));
    wr16(m, a4 + 0x00A0u, (uint16_t)(rd16(m, a4 + 0x00A0u) - d2));
done:
    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                   /* 0x0C1B66 rts */
}

/* 0x0C1B68: run the 0x0C3ADC effect spawn when script bit {12:1} is set. */
static void h_c1b68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t script = rd32(m, r->a[4] + 0x009Cu);

    if ((rd8(m, script + 0x21u) & 0x08u) != 0u) {    /* 0x0C1B68 bftst ; beq */
        push_long(m, r, 0x0C1B7Au);                  /* 0x0C1B74 jsr $c3adc.l */
        s_c3adc(m, r);
    }
    r->a[7] += 4u;                                   /* 0x0C1B7A rts */
}

/* 0x0C20D6: contact probe in front of the object; D2.w = 0xFF (-1) on a hit. */
static void h_c20d6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3;
    uint32_t a0 = r->a[0];
    uint16_t w;

    if (rd32(m, a4 + 0x009Cu) == 0u)                 /* 0x0C20D6 beq.w */
        goto l216a;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C20E2 bmi.w */
        goto l216a;
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)         /* 0x0C20EA ble */
        goto l216a;
    if (rd16(m, a4 + 0x0046u) != 0u)                 /* 0x0C20F0 bne */
        goto l216a;

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x00E2u) + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(r->d[3], rd16(m, a4 + 0x0066u));   /* 0x0C20FA */
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);   /* 0x0C20FE ([$ae,a4],$c) */
    d0 &= 0x00002000u;                               /* 0x0C2106 andi.l #$2000 */
    r->d[0] = d0;
    if (w_of(d0) != 0u) {                            /* 0x0C210C beq */
        if (rd16(m, a4 + 0x006Au) != 0u)             /* 0x0C2112 bne */
            d2 = set_word(d2, (uint16_t)(w_of(d2) + 6u)); /* 0x0C2118 */
        else
            d2 = set_word(d2, (uint16_t)(w_of(d2) - 6u)); /* 0x0C2114 */
        r->d[2] = d2;
    }
    d1 = set_word(r->d[1], w_of(d3));                /* 0x0C211A move.w d3,d1 */
    d0 = set_word(r->d[0], w_of(d2));                /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)(w_of(d1) + 1u));    /* 0x0C211E addq.w #1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C2126u);                      /* 0x0C2120 jsr $bd8ce.l */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00EAu) + rd16(m, a4 + 0x00A4u)));
    d1 = set_word(d1, (uint16_t)(w_of(d1) - 1u));    /* 0x0C212E subq.w #1 */
    r->d[1] = d1;
    if ((int16_t)w_of(d1) > (int16_t)w_of(d0))       /* 0x0C2132 cmp.w d0,d1 ; bgt */
        goto l216a;
    d3 = set_word(d3, (uint16_t)(w_of(d3) - w_of(d0))); /* 0x0C2134 sub.w d0,d3 */
    d1 = set_word(d1, w_of(d0));                     /* 0x0C2136 move.w d0,d1 */
    d0 = set_word(d0, w_of(d2));                     /* 0x0C2138 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    r->a[0] = a0;
    push_long(m, r, 0x0C2140u);                      /* 0x0C213A jsr $bd546.l */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)w_of(d0) < 0)                       /* 0x0C2140 bpl */
        goto l216a;

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00F4u) + rd16(m, a4 + 0x00A4u)));
    d0 = set_word(r->d[0], w_of(d2));                /* 0x0C214A move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0C2152u);                      /* 0x0C214C jsr $bd546.l */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)w_of(d0) <= 0)                      /* 0x0C2152 ble */
        goto l216a;
    w = (uint16_t)(w_of(d0) - 2u);                   /* 0x0C2154 subq.w #2 */
    d0 = set_word(r->d[0], w);
    if (w != 0u)                                     /* 0x0C2156 bne */
        goto l216a;
    if (rd16(m, a0 + 0x0004u) == 0u)                 /* 0x0C2158 beq */
        goto l216a;
    if ((int16_t)rd16(m, a0 + 0x001Eu) >= 0)         /* 0x0C2162 bge */
        goto l216a;
    d3 = set_word(r->d[3], (uint16_t)(0u - w_of(r->d[3]))); /* 0x0C2164 neg.w d3 */
    r->d[2] = 0x000000FFu;                           /* 0x0C2166 moveq #$ff,d2 */
    r->a[7] += 4u;                                   /* 0x0C216C rts */
    return;

l216a:
    r->d[2] = set_word(r->d[2], 0u);                 /* 0x0C216A moveq #$0,d2 */
    r->a[7] += 4u;                                   /* 0x0C216C rts */
}

/* 0x0C2416: HUD/sprite refresh: 0x0C25A6 first, then the A4+0x70 timer and the
 * script-record sound of the current animation step. */
static void h_c2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3;
    uint32_t a1, script;
    uint16_t w;

    push_long(m, r, 0x0C241Au);                      /* 0x0C2416 bsr $c25a6 */
    Ea_0C25A6(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];

    wr16(m, a4 + 0x0846u, 0u);                       /* 0x0C241A clr.w */
    w = rd16(m, a4 + 0x0070u);                       /* 0x0C241E */
    if ((int16_t)w >= 0)                             /* 0x0C2422 bmi */
        wr16(m, a4 + 0x0070u, (uint16_t)(w - 1u));   /* 0x0C2424 subq.w */

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0C242C beq.w */
        goto l24cc;
    script = rd32(m, a4 + 0x009Cu);
    if ((rd32(m, script + 0x0020u) & 0x00400000u) == 0u) /* 0x0C2430 bftst {9:1} */
        goto l24cc;
    if ((int16_t)rd16(m, script + 0x002Eu) >= 0)     /* 0x0C2446 bpl */
        goto l2462;
    if ((int16_t)rd16(m, a4 + 0x0070u) < 0)          /* 0x0C244C bmi.w */
        goto l24cc;
    wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));    /* 0x0C2450 */
    wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));    /* 0x0C2456 */
    wr16(m, a4 + 0x0070u, 0xFFFFu);                  /* 0x0C245C */

l2462:
    a1 = rd32(m, script + 0x002Au);                  /* 0x0C2462 */
    d1 = set_word(d1, rd16(m, a1));                  /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    r->d[1] = d1;
    if (w_of(d1) != 0u) {                            /* 0x0C246C beq 0x0C2484 */
        uint32_t t = rd16(m, a5 - 0x785Eu);
        t = (uint32_t)(uint16_t)((t << 8) | (t >> 8)); /* 0x0C2472 rol.w #8 */
        t = (uint32_t)(uint16_t)(t * w_of(d1));      /* 0x0C2474 mulu.w d1,d0 */
        t = (t << 16) | (t >> 16);                   /* 0x0C2476 swap */
        d0 = set_word(d0, (uint16_t)(t << 3));       /* 0x0C2478 lsl.w #3 */
        r->d[0] = d0;
        if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)s16(d0)) <= 0) /* 0x0C247A */
            goto l24cc;
        a1 += (uint32_t)(int32_t)s16(d0);            /* 0x0C2482 adda.w */
    }
    d0 = set_word(d0, rd16(m, a4 + 0x0004u));        /* 0x0C2484 move.w $4(a4),d0 */
    a1 = rd32(m, a1 + 4u * (uint32_t)(int32_t)s16(d0)); /* 0x0C2488 movea.l (a1,d0.w*4) */
    r->a[1] = a1;
    d1 = set_word(d1, rd16(m, a4 + 0x082Eu));        /* 0x0C248C */
    d0 = set_word(d0, rd16(m, a4 + 0x082Cu));        /* 0x0C2490 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C249Au);                      /* 0x0C2494 jsr $bde8c */
    s_bde8c(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    d1 = r->d[1];

    d3 = set_word(d3, rd16(m, a1 + 2u * (uint32_t)s16(d0))); /* 0x0C249A */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x082Cu) - rd16(m, a5 + 0x1BC8u)));
    d2 = set_word(d2, (uint16_t)(w_of(d2) - 0x00A0u)); /* 0x0C24A6 subi.w #$a0 */
    d2 = set_word(d2, asr16(w_of(d2), 1));           /* 0x0C24AA asr.w #1 */
    push_word(m, r, w_of(d3));                       /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x0C24B4u);                      /* 0x0C24AE jsr $2f3a */
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;                                   /* 0x0C24B4 addq.l #2,a7 */
    if ((int16_t)rd16(m, script + 0x0030u) < 0) {    /* 0x0C24B6 bpl */
        push_word(m, r, w_of(d2));                   /* 0x0C24C0 */
        push_word(m, r, w_of(d3));                   /* 0x0C24C2 */
        push_long(m, r, 0x0C24CAu);                  /* 0x0C24C4 jsr $34a0 */
        s_34a0(m, r, a5);
        r->a[7] += 4u;                               /* 0x0C24CA addq.l #4,a7 */
    }

l24cc:
    wr16(m, a4 + 0x0830u, rd16(m, a4 + 0x0080u));    /* 0x0C24CC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                   /* 0x0C24D2 rts */
}

/* 0x14FD52: hand the object in the stack argument to the first free slot of
 * the 8-entry ring at A5+0x4DCA whose 0x150172 overlap test fails. */
static void h_14fd52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x14FD52 movea.l $4(a7),a0 */
    uint32_t a1 = r->a[5] + 0x4DCAu;                 /* 0x14FD56 */
    uint16_t d3 = 7u;                                /* 0x14FD5A */
    uint32_t a4 = r->a[4];

    r->a[0] = a0;
    for (;;) {
        uint32_t slot = rd32(m, a1);                 /* 0x14FD5E tst.l (a1) */
        if (slot == 0u)                              /* 0x14FD60 beq */
            goto next;
        a4 = slot;                                   /* 0x14FD64 movea.l (a1),a4 */
        r->a[4] = a4;
        r->d[0] = 0u;                                /* 0x14FD66 moveq #0,d0 */
        push_long(m, r, 0x14FD6Cu);                  /* 0x14FD68 bsr $150172 */
        Ea_150172(m, r);
        if (w_of(r->d[0]) == 0u)                     /* 0x14FD6E beq */
            goto next;
        wr32(m, a4 + 0x00D4u, a0);                   /* 0x14FD72 move.l a0,$d4(a4) */
        wr16(m, a4 + 0x0056u, 0u);                   /* 0x14FD76 move.w #$0,$56(a4) */
        wr32(m, a1, 0u);                             /* 0x14FD7C move.l #$0,(a1) */
        break;                                       /* 0x14FD82 */
    next:
        a1 += 4u;                                    /* 0x14FD84 lea.l $4(a1),a1 */
        if (d3 == 0u) {                              /* 0x14FD88 dbra d3 */
            r->d[0] = set_word(r->d[0], 0u);         /* 0x14FD8C moveq #$0,d0 */
            break;
        }
        d3 = (uint16_t)(d3 - 1u);
    }
    r->a[7] += 4u;                                   /* 0x14FD8E rts */
}

/* 0x0C2706: run the script record's +0xC 0x1000 hook through 0x14FD52. */
static void h_c2706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, rd32(m, a4 + 0x0072u));    /* 0x0C2706 ([$72,a4]) */
    uint32_t sp;

    r->a[0] = a0;
    if ((rd32(m, a0 + 0x000Cu) & 0x1000u) == 0u) {   /* 0x0C2716 beq 0x0C272A */
        r->a[7] += 4u;
        return;
    }
    sp = r->a[7];
    r->a[7] = sp - 24u;                              /* 0x0C2718 movem.l d1-d3/a0-a1/a4 */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, a4);
    push_long(m, r, a4);                             /* 0x0C271C move.l a4,-(a7) */
    push_long(m, r, 0x0C2724u);                      /* 0x0C271E jsr $14fd52 */
    h_14fd52(m, r);
    r->a[7] += 4u;                                   /* 0x0C2724 addq.w #$4,a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                 /* 0x0C2726 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                               /* 0x0C272A rts */
}

/* 0x0C38F0: play the step sound selected by A4+0x4E through the word table at
 * 0x0C38EA (0x92, 0x91, 0x4B) via the 0x002F3A queue. */
static void h_c38f0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3 = rd16(m, r->a[4] + 0x004Eu);        /* 0x0C38F0 move.w $4e(a4),d3 */

    d3 = rd16(m, 0x000C38EAu + 2u * (uint32_t)(int32_t)s16(d3)); /* 0x0C38F4 */
    r->d[3] = set_word(r->d[3], d3);
    push_word(m, r, d3);                             /* 0x0C38F8 move.w d3,-(a7) */
    push_long(m, r, 0x0C3900u);                      /* 0x0C38FA jsr $2f3a.l */
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;                                   /* 0x0C3900 addq.l #$2,a7 */
    r->a[7] += 4u;                                   /* 0x0C3902 rts */
}

/* 0x0C0196: fall through into the 0x0C019E easing only when A4+0x7E is clear;
 * otherwise tail-jump to 0x0C03CA, which is a bare rts. */
static int h_c0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x007Eu) != 0u) {          /* 0x0C019A bne.w $c03ca */
        r->a[7] += 4u;                               /* 0x0C03CA rts */
        return 0;
    }
    Ea_0C019E(m, r);                                 /* 0x0C019E fall-through */
    return 0;
}

static int ea_0c342c_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0C3432u);                      /* 0x0C342C jsr $bfa96.l */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C3438u);                      /* 0x0C3432 jsr $c0196.l */
    if (h_c0196(m, r) < 0)
        return -1;
    if (rd16(m, a4 + 0x0848u) != 0u)                 /* 0x0C3438 tst.w ; bne.b */
        goto L_A450;
    push_long(m, r, 0x0C3444u);                      /* 0x0C343E jsr $c07d6.l */
    Ea_0C07D6(m, r);
    push_long(m, r, 0x0C344Au);                      /* 0x0C3444 jsr $c177a.l */
    Ea_0C177A(m, r);
    push_long(m, r, 0x0C3450u);                      /* 0x0C344A jsr $c0e92.l */
    Ea_0C0E92(m, r);

L_A450:
    push_long(m, r, 0x0C3456u);                      /* 0x0C3450 jsr $c1b00.l */
    h_c1b00(m, r);
    push_long(m, r, 0x0C345Cu);                      /* 0x0C3456 jsr $c1b68.l */
    h_c1b68(m, r);
    push_long(m, r, 0x0C3462u);                      /* 0x0C345C jsr $c2062.l */
    Ea_0C2062(m, r);
    if (rd16(m, a5 + 0x1BEEu) != 0u)                 /* 0x0C3462 tst.w ; bne.b */
        goto L_A4AA;
    push_long(m, r, 0x0C346Eu);                      /* 0x0C3468 jsr $c216e.l */
    Ea_0C216E(m, r);
    if (w_of(r->d[2]) == 0u)                         /* 0x0C346E beq.b */
        goto L_A48A;
    /* 0x0C3470 jsr $c2216.l ; 0x0C3476 clr.l $52(a4) ; 0x0C347A bsr.w $c38f0 ;
     * 0x0C347E movea.l ([$72,a4],$4),a0 ; 0x0C3486 jmp (a0). The script record
     * switch 0x0C2216 is decompiled, but the handler jump is a dynamic ROM
     * pointer, so this path stops here. */
    push_long(m, r, 0x0C3476u);
    if (s_c2216(m, r, 0x000C21ECu) < 0)
        return -1;
    wr32(m, a4 + 0x0052u, 0u);                       /* 0x0C3476 clr.l $52(a4) */
    push_long(m, r, 0x0C347Eu);                      /* 0x0C347A bsr.w $c38f0 */
    h_c38f0(m, r);
    return -1;                                       /* 0x0C3486 jmp (a0) */

L_A48A:
    push_long(m, r, 0x0C3490u);                      /* 0x0C348A jsr $c20d6.l */
    h_c20d6(m, r);
    if (w_of(r->d[2]) == 0u)                         /* 0x0C3490 beq.b */
        goto L_A4AA;
    /* 0x0C3492 jsr $c2204.l ; 0x0C3498 clr.l $52(a4) ; 0x0C349C bsr.w $c38f0 ;
     * 0x0C34A0 movea.l ([$72,a4],$4),a0 ; 0x0C34A8 jmp (a0) */
    push_long(m, r, 0x0C3498u);
    if (s_c2216(m, r, 0x000C21F8u) < 0)
        return -1;
    wr32(m, a4 + 0x0052u, 0u);                       /* 0x0C3498 clr.l $52(a4) */
    push_long(m, r, 0x0C34A0u);                      /* 0x0C349C bsr.w $c38f0 */
    h_c38f0(m, r);
    return -1;                                       /* 0x0C34A8 jmp (a0) */

L_A4AA:
    push_long(m, r, 0x0C34B0u);                      /* 0x0C34AA jsr $c2416.l */
    h_c2416(m, r);
    push_long(m, r, 0x0C34B6u);                      /* 0x0C34B0 jsr $c2706.l */
    h_c2706(m, r);
    push_long(m, r, 0x0C34BAu);                      /* 0x0C34B6 jmp $c24d4.l */
    if (Ea_0C24D4(m, r) != 0) ea_callee_bailed = 1;
    return 0;
}

/* 0x0C342C leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C342C(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    const uint32_t sp = r->a[7];
    int rc = ea_0c342c_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    { int ea_rc = (rc); return ea_callee_bailed ? -1 : ea_rc; }
}
