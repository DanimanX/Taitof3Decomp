/* ROM 0x159E44: spawn a central effect and two terrain-clamped side effects. */
#include "ea_auto.h"

static int init_effect(const f3mem_t *m, f3regs_t *r);

/* cmp2.w (ea),Dn: 1 when the word is outside the signed {lo, hi} pair. */
static int OutsideBounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static int Sub_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */
            int32_t off = (int32_t)(int16_t)x;
            uint32_t bits;

            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            /* 0x0BD538 bftst (a0){D0:1}: the extension word 0x0801 has DOFF
             * set (bit 11) with D0 as the offset and 1 as the width, so the
             * row's column is the bit offset. 0x0BD53C sne.b ; 0x0BD53E ext.w. */
            bits = (rd8(m, a0 + (uint32_t)(off >> 3)) >>
                    (7u - ((uint32_t)off & 7u))) & 1u;
            d0 = set_word((uint32_t)off, bits ? 0xFFFFu : 0u);
            *pa0 = a0;
            z = bits == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD546: region lookup over the count at 0x41B818 and the record pointers
 * at 0x41B81C (each record: box 1 = +0x34..+0x3E, optional box 2 =
 * +0x24..+0x2E). D0 = 1 first box, 2 second box, 0 no hit; A0 = the record
 * (or the row pointer when 0x0BD516 short-circuits).
 * Returns the flags it leaves for the caller's bgt/bne:
 *   0 = no record (moveq #0,d0: Z set),
 *   1 = record found (moveq #1/#2,d0: Z clear, N clear),
 *   2 = grid bit set (0x0BD516's ext.w left 0xFFFF: Z clear, N set). */
static int Sub_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2];
    uint32_t a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = Sub_BD516(m, r, a5, &d0, &d1, &a0);
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);        /* 0x0BD54C movem.w (a7)+ */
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
        *pd0 = 0u;                                   /* moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, d2);
    d2 = set_word(d2, rd16(m, 0x41B818u));           /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    d2w = (uint16_t)d2;
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!OutsideBounds(m, a0 + 0x0034u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        /* 0x0BD57C: the optional second box */
        if (rd32(m, a0 + 0x0024u) != 0u &&
            !OutsideBounds(m, a0 + 0x0024u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x002Cu, (uint16_t)d1)) {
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
/* 0x0039C0: take a 0x3A-long object slot off the 0x60EE(A5) free list into A4
 * (D0 = it) and zero it, or return D0 = 0 when the list reached its end marker
 * 0x403090. Contains the 0x0039E0 fill loop it bsr's. */
static void S_0039C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0039C0 movea.l -$60ee(a5),a0 ; 0x0039C4 cmpa.l #$403090,a0 ; bcc.b $39dc */
    uint32_t a0 = rd32(m, a5 - 0x60EEu);
    r->a[0] = a0;
    if (a0 < 0x403090u) {
        /* 0x0039CC movea.l (a0),a4 ; 0x0039CE move.l a4,d0 ; 0x0039D0 clr.l (a0)+ */
        r->a[4] = rd32(m, a0);
        r->d[0] = r->a[4];
        wr32(m, a0, 0u);
        /* 0x0039D2 move.l a0,-$60ee(a5) */
        wr32(m, a5 - 0x60EEu, a0 + 4u);
        /* 0x0039D6 bsr.w $39e0: movea.l a4,a0 ; move.w #$39,d2 ; moveq #$0,d1 ;
         * move.l d1,(a0)+ ; dbra d2 (0x3A longs), then the rts of 0x39DE. */
        uint32_t upper = r->d[2];
        push_long(m, r, 0x0039DAu);
        Ea_0039E0(m, r);
        r->d[2] = set_word(upper, r->d[2]);
        /* 0x0039DA bra.b $39de */
    } else {
        r->d[0] = 0u;                                       /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                          /* 0x0039DE rts */
}

/* 0x0A68FE: take a sub-record off the 0xAE8(A5) free list into $4(A4) and
 * initialise it; D0 = the record, or 0 when the list reached 0x407518. */
static void S_A68FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0A68FE movea.l -$ae8(a5),a0 ; 0x0A6902 cmpa.l #$407518,a0 ; bcc.b $a6936 */
    uint32_t a0 = rd32(m, a5 - 0xAE8u);
    r->a[0] = a0;
    if (a0 < 0x407518u) {
        uint32_t a1 = rd32(m, a0);                          /* 0x0A690A movea.l (a0),a1 */
        r->a[1] = a1;
        r->d[0] = a1;                                       /* 0x0A690C move.l a1,d0 */
        wr32(m, a0, 0u);                                    /* 0x0A690E clr.l (a0)+ */
        wr32(m, a5 - 0xAE8u, a0 + 4u);                      /* 0x0A6910 */
        wr32(m, r->a[4] + 4u, a1);                          /* 0x0A6914 move.l a1,$4(a4) */
        wr16(m, a1, 0u);                                    /* 0x0A6918 clr.w (a1) */
        wr16(m, a1 + 0x08u, 0u);                            /* 0x0A691A clr.w $8(a1) */
        wr16(m, a1 + 0x04u, 0u);                            /* 0x0A691E clr.w $4(a1) */
        wr16(m, a1 + 0x0Cu, 0u);                            /* 0x0A6922 clr.w $c(a1) */
        wr16(m, a1 + 0x10u, 0u);                            /* 0x0A6926 clr.w $10(a1) */
        wr8(m, a1 + 0x12u, 0xFFu);                          /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, a1 + 0x13u, 0u);                             /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                                       /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                          /* 0x0A6938 rts */
}

/* 0x0A6954: hand the sub-record at $4(A4) back to the 0xAE8(A5) free list. */
static void S_A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0A6954 move.l $4(a4),d0 ; beq.b $a6974 */
    uint32_t d0 = rd32(m, r->a[4] + 4u);
    if (d0 != 0u) {
        uint32_t a1 = d0;                                   /* 0x0A695A movea.l d0,a1 */
        uint32_t a0 = rd32(m, a5 - 0xAE8u);                 /* 0x0A695C */
        r->a[1] = a1;
        wr32(m, a0 - 4u, a1);                               /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0xAE8u, a0 - 4u);                      /* 0x0A6962 */
        r->a[0] = a0 - 4u;
        wr8(m, a1 + 0x13u, 0u);                             /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, r->a[4] + 4u, 0u);                          /* 0x0A696C move.l #$0,$4(a4) */
    }
    r->a[7] += 4u;                                          /* 0x0A6974 rts */
}

/* 0x00393C: create one object with the staged spawn record (-$60C0/-$60C6/
 * -$60C4/-$60C2 at A5) and dispatch the per-type initialiser picked from the
 * 0xA6352 pointer table by (id-1)&0xFF. The staged record is written by the
 * caller right before each call. */
static int S_00393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1;
    int rc = 0;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7): stores A4,A2,A1,A0,D2,D1 */
    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    /* 0x003940 bsr.w $39c0 ; 0x003944 movem.l d0,-(a7) */
    push_long(m, r, 0x3944u);
    S_0039C0(m, r);
    push_long(m, r, r->d[0]);
    /* 0x003948 tst.l d0 ; beq.b $39b6 */
    if (r->d[0] != 0u) {
        /* 0x00394C jsr $a68fe.l ; 0x003952 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x3952u);
        S_A68FE(m, r);
        if (r->d[0] != 0u) {
            uint32_t a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            /* 0x00395A move.l #$0,$38(a4) */
            wr32(m, a4 + 0x38u, 0u);
            /* 0x003962 move.l -$60e2(a5),d1 ; bne.b $396c */
            d1 = rd32(m, a5 - 0x60E2u);
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);                 /* 0x003968 */
            /* 0x00396C move.l a4,-$60e2(a5) ; 0x003970 move.l d1,$34(a4) ; beq.b $397c */
            wr32(m, a5 - 0x60E2u, a4);
            wr32(m, a4 + 0x34u, d1);
            if (d1 != 0u)                                   /* 0x003974 */
                wr32(m, d1 + 0x38u, a4);                    /* 0x003976 movea.l d1,a0 ; move.l a4,$38(a0) */
            /* 0x00397C move.w -$60c0(a5),$5c(a4) */
            wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60C0u));
            /* 0x003982 move.w $1bac(a5),$d2(a4) */
            wr16(m, a4 + 0xD2u, rd16(m, a5 + 0x1BACu));
            /* 0x003988 move.w -$60c6(a5),$46(a4) */
            wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C6u));
            /* 0x00398E move.w -$60c4(a5),$4a(a4) */
            wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C4u));
            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x60C2u));
            wr16(m, a4 + 0x5Au, (uint16_t)r->d[1]);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu));
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0xA6352u;
            r->a[1] = rd32(m, 0xA6352u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ; 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            rc = init_effect(m, r);
            r->d[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
    }
    /* 0x0039B6 movem.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x0039BE rts */
    return rc;
}

/* 0x14F550: sample terrain and attach the effect to a region if present. */
static void effect_terrain(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    push_long(m, r, 0x14F55Eu);
    Ea_0BD9F2(m, r);
    uint32_t record = r->a[0];
    wr16(m, a4 + 0xBCu, r->d[0]);
    for (unsigned i = 0; i < 8u; i += 2u)
        wr16(m, a4 + 0xBEu + i, rd16(m, record + i));
    r->d[1] = set_word(r->d[1], r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    push_long(m, r, 0x14F584u);
    int hit = Sub_BD546(m, r, r->a[5], &r->d[0], &r->d[1], &r->a[0]);
    wr32(m, a4 + 0xC6u, hit == 1 ? r->a[0] : 0u);
    r->a[7] += 4u;
}

/* 0x15F76C, 0x15F808: initialize the two effect types selected by 0x00393C. */
static int init_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = r->a[1], a4 = r->a[4];
    int central = target == 0x15F76Cu;
    if (!central && target != 0x15F808u) {
        r->a[7] += 4u;
        return -1;
    }
    wr16(m, a4 + 0x5Eu, 0);
    wr16(m, a4 + 0x4Eu, 2);
    wr32(m, a4 + 0x64u, 0);
    wr32(m, a4 + 0x68u, 0);
    wr32(m, a4 + 0x90u, 0x5C00u);
    wr16(m, a4 + 0x52u, 0);
    wr16(m, a4 + 0x54u, 3);
    if (central)
        wr32(m, a4 + 0xD4u, 0);
    uint16_t stage = rd16(m, r->a[5] - 0x6104u);
    uint16_t tile = stage == 2 ? 0x76u : stage == 3 ? 0x68u : 0x2Eu;
    wr16(m, a4 + 0x96u, tile);
    if (central)
        wr16(m, a4 + 0xD4u, rd16(m, a4 + 0x54u));

    /* 0x15F7D0, 0x15F85E: sample the floor, then install the effect script. */
    push_word(m, r, rd16(m, a4 + 0x4Au));
    push_word(m, r, rd16(m, a4 + 0x46u));
    push_long(m, r, central ? 0x15F7DEu : 0x15F86Cu);
    effect_terrain(m, r);
    r->a[7] += 4u;
    wr32(m, a4 + 0x1Cu, central ? 0x15F922u : 0x15F986u);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0);
    push_long(m, r, central ? 0x15F7FAu : 0x15F888u);
    S_A6954(m, r);
    wr32(m, a4 + 4u, 0);

    /* 0x003A4A: install the generic object handlers and arm the script. */
    wr32(m, a4 + 0x0Cu, 0x003A9Au);
    wr32(m, a4 + 0x10u, 0x003AA0u);
    wr32(m, a4 + 0x14u, 0x003AA6u);
    wr32(m, a4 + 0x18u, 0x003AACu);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    r->a[6] = 0x003A7Au;
    wr32(m, a4, r->a[6]);
    r->a[7] += 4u;
    return 0;
}

/* 0x0BD5B6, 0x0BD620: search the left or right edge of the selected map row. */
static void find_edge(const f3mem_t *m, f3regs_t *r, int right)
{
    uint32_t a5 = r->a[5];
    push_word(m, r, r->d[2]);
    uint16_t row = (uint16_t)((int16_t)(r->d[0] - rd16(m, a5 + 0x99Au)) >> 1);
    uint16_t col = (uint16_t)((int16_t)(r->d[1] - rd16(m, a5 + 0x998u)) >> 2);
    uint32_t a0 = 0x0BD5AEu;
    uint16_t edge = right ? 0x7FFFu : 0x8000u;
    if (row < rd16(m, a5 + 0x99Eu) && col < rd16(m, a5 + 0x99Cu)) {
        a0 = rd32(m, a5 + (right ? 0x990u : 0x98Cu));
        int16_t row_offset = (int16_t)(0u - rd16(m, a0 + 2u * row));
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(2 * row_offset - 2));
        int16_t x = (int16_t)r->d[1];
        edge = rd16(m, a0);
        while (right ? x > (int16_t)edge : x < (int16_t)edge) {
            a0 += 4u;
            edge = rd16(m, a0);
        }
        a0 += 2u;
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], edge);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] += 6u;
}

/* 0x159E50, 0x159EA0, 0x159EF0: stage the coordinates and copy the source timer. */
static int spawn_at(const f3mem_t *m, f3regs_t *r, uint16_t type, uint32_t ret)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Au) - 2u);
    wr16(m, a5 - 0x60C6u, r->d[2]);
    wr16(m, a5 - 0x60C4u, r->d[0]);
    wr16(m, a5 - 0x60C2u, type);
    push_long(m, r, ret);
    int result = S_00393C(m, r);
    if (result >= 0 && r->d[0]) {
        r->a[0] = r->d[0];
        wr16(m, r->a[0] + 0xCCu, rd16(m, a4 + 0xCCu));
    }
    return result;
}

int Ea_159E44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    /* 0x159E44: spawn the center effect. */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x46u));
    if (spawn_at(m, r, 0x164u, 0x159E64u) < 0)
        return -1;

    /* 0x159E72, 0x159EC2: place the side effects within the floor edges. */
    for (int right = 0; right <= 1; ++right) {
        uint16_t x = rd16(m, a4 + 0x46u);
        int16_t candidate = (int16_t)(x + (right ? 24 : -24));
        r->d[2] = set_word(r->d[2], candidate);
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Au) - 2u);
        r->d[1] = set_word(r->d[1], x);
        push_long(m, r, right ? 0x159EDEu : 0x159E8Eu);
        find_edge(m, r, right);
        int16_t edge = (int16_t)r->d[0];
        if (right ? edge <= candidate : edge >= candidate)
            r->d[2] = set_word(r->d[2], edge + (right ? -4 : 4));
        if (spawn_at(m, r, 0x17Fu, right ? 0x159F04u : 0x159EB4u) < 0)
            return -1;
    }
    r->a[7] += 4u;                                  /* 0x159F12 */
    return 0;
}
