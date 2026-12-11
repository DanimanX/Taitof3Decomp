/* ROM 0x040272: frame driver of the "drift" object state. D0.b walks the +0x6a(A4)
 * frame counter: while the +0xd0(A4) alive flag is set it hands over to 0x04063C
 * (counter <= 0x30) or 0x04078C (past it); with the flag clear it advances the
 * counter and either launches (>= 0x80: new state 0x040352, 1.5x the +0x64(A4)
 * speed via 0x03A8EA) or wraps the +0x10/+0x18 velocity through the 0x9E5E table:
 *
 *   040272  moveq #0,d0 ; move.b $6a(a4),d0 ; cmpi.w #$30,d0 ; bhi $40286
 *   04027E  tst.b $d0(a4) ; bne $4063c
 *   040286  tst.b $d0(a4) ; bne $4078c
 *   04028E  addq.b #1,d0 ; move.b d0,$6a(a4) ; cmpi.w #$80,d0 ; bmi $402f2
 *
 * The captured calls only reach the 0x0402F2 wrap path (counter 0x07..0x24, the
 * +0xd0(A4) flag clear); the 0x04029C launch block and its 0x03A8EA helper are
 * translated from the bytes but no capture reaches them yet, not counted. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0 = sign-extended word of the 0x9F76 angle table indexed by D0.b. */
static void sAng9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x00FFu); /* 0x009E62 andi.w #$ff, d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u +
                                               (uint32_t)(r->d[0] & 0xFFu) * 2u); /* 0x009E66..6A */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
}

/* ROM 0x03A8EA: load D0/D1 from A4+0x8/+0xc, clamp D1 against the sprite-size
 * limits at A5-0x34e4 / A5-0x33e4 (0x00B7B6) and pick the object's buffer at
 * A5-0x34ec or A5-0x33ec in A1.  Entry 0x03A8EA is only the movem that falls
 * into 0x03A8F0, so both are one routine. */
static void sSub3A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d4w;

    /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    /* 0x03A8F0 move.b -$34ee(a5), d4 ; 0x03A8F4 beq.b $3a92a */
    d4w = (uint16_t)((r->d[4] & 0xFF00u) | rd8(m, a5 - 0x34EEu));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)d4w;
    if ((uint8_t)d4w == 0u) {
        goto lo;
    }
    /* 0x03A8F6 btst.b #$1, d4 ; 0x03A8FA beq.b $3a92a */
    if ((d4w & 0x0002u) == 0u) {
        goto lo;
    }
    /* 0x03A8FC btst.b #$0, d4 ; 0x03A900 beq.b $3a930 */
    if ((d4w & 0x0001u) == 0u) {
        goto hi;
    }

    push_long(m, r, r->d[1]);                           /* 0x03A902 movem.l d0-d1,-(a7) */
    push_long(m, r, r->d[0]);
    /* 0x03A906 movem.l -$34e4(a5), d2-d3 ; 0x03A90C jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    /* 0x03A912 move.w d1, d4 */
    d4w = (uint16_t)r->d[1];
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)d4w;
    /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x03A918 movem.l -$33e4(a5), d2-d3 ; 0x03A91E jsr $b7b6.l */
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    /* 0x03A924 cmp.w d4, d1 ; 0x03A926 bls.b $3a930 */
    if ((uint16_t)r->d[1] <= d4w) {
        goto hi;
    }
    /* 0x03A928 move.w d4, d1 ; falls into 0x03a92a */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d4w;

lo:
    r->a[1] = a5 - 0x34ECu;                             /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                      /* 0x03A92E rts */
    return;

hi:
    r->a[1] = a5 - 0x33ECu;                             /* 0x03A930 lea.l -$33ec(a5), a1 */
    r->a[7] += 4u;                                      /* 0x03A934 rts */
}

/* ROM 0x0308A4: set (0xFF) the byte at every 0x1C0-stride plane whose bit is set in D0.b (D2 planes). */
static void sScan308A4(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t d2w)
{
    uint16_t d1w = 0u;

    r->d[1] = 0u;                                       /* 0x0308A4 moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], d2w);
    for (;;) {
        if ((r->d[0] & (1u << (d1w & 31u))) != 0u) {    /* 0x0308A6 btst.l d1, d0 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                          /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                   /* 0x0308AC lea.l $1c0(a1), a1 */
        d1w = (uint16_t)(d1w + 1u);                     /* 0x0308B0 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if (!(d1w < d2w)) {                             /* 0x0308B2 cmp.w d2, d1 ; 0x0308B4 bcs */
            break;
        }
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x0308B6 rts */
}

/* ROM 0x030880: release the two 8-bit plane masks at A4+0x3c / +0x3e (0x1C0-stride entries at
   A5+0x464a / A5+0x544a) and clear the 4-byte mask block. */
static int sRelease30880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;

    r->a[0] = a0;                                       /* 0x030880 lea.l $3c(a4), a0 */
    r->d[2] = 8u;                                       /* 0x030884 moveq #$8, d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);     /* 0x030886 move.b (a0), d0 */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x030888 beq.b $30892 */
        r->a[1] = a5 + 0x464Au;                         /* 0x03088A lea.l $464a(a5), a1 */
        push_long(m, r, 0x00030892u);                   /* 0x03088E jsr $308a4(pc) */
        sScan308A4(m, r, r->a[1], 8u);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0), d0 */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x030896 beq.b $308a0 */
        r->a[1] = a5 + 0x544Au;                         /* 0x030898 lea.l $544a(a5), a1 */
        push_long(m, r, 0x000308A0u);                   /* 0x03089C jsr $308a4(pc) */
        sScan308A4(m, r, r->a[1], 8u);
    }
    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
    return 0;
}

/* ROM 0x40D6A: off-screen cull: release the object's plane masks and kill its counter. */
static int sCull40D6A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040D70u);                       /* 0x040D6A jsr $30880.l */
    sRelease30880(m, r);
    wr16(m, r->a[4], 0u);                               /* 0x040D70 clr.w (a4) */
    r->a[7] += 4u;                                      /* 0x040D72 rts */
    return 0;
}

/* ROM 0x40B5A: per-frame tick of the 0x40404/0x4045A/0x40272 states: hit points at +0x36
   (0x30798 and 0x25632), shot timer at +0x3a, anchor A0 from +0x8a/+0x76, project via 0x2DB44,
   draw via 0x30738 and 0x2B310, then the +0x6c blink/cull test. */
static int sBody40B5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d3w, d5w;

    push_long(m, r, 0x00040B60u);                       /* 0x040B5A jsr $30798.l */
    Gl_030798(m, r);
    /* 0x040B60 tst.l d1 ; 0x040B62 sne.b $d0(a4) */
    wr8(m, a4 + 0xD0u, (r->d[1] != 0u) ? 0xFFu : 0x00u);
    d0w = (uint16_t)r->d[1];                            /* 0x040B66 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x040B68 beq.b $40b7e */
        d1w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);    /* 0x040B6A sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, d1w);
        if ((d1w & 0x8000u) != 0u) {
            return -1;                                  /* 0x040B6E bmi.w $40da2 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x040B72 tst.w $3a(a4) */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x040B78 */
        }
    }
    push_long(m, r, 0x00040B84u);                       /* 0x040B7E jsr $25632.l */
    Gl_025632(m, r);
    d0w = (uint16_t)r->d[1];                            /* 0x040B84 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                    /* 0x040B86 beq.b $40ba0 */
        d0w = (uint16_t)(d0w & 0x3FFFu);                /* 0x040B88 andi.w #$3fff, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);    /* 0x040B8C sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, d1w);
        if ((d1w & 0x8000u) != 0u) {
            return -1;                                  /* 0x040B90 bmi.w $40d46 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x040B94 */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x040B9A */
        }
    }

    /* 0x040BA0 move.w $46(a4), d3 ; 0x040BA4 move.w $3a(a4), d0 */
    d3w = rd16(m, a4 + 0x46u);
    r->d[3] = set_word(r->d[3], d3w);
    d0w = rd16(m, a4 + 0x3Au);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                            /* 0x040BA8 bmi.b $40bb4 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x040BAA subq.w #$1, d0 */
        wr16(m, a4 + 0x3Au, d0w);                       /* 0x040BAC */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {                        /* 0x040BB0 bmi.b $40bb4 */
            r->d[3] = 2u;                               /* 0x040BB2 moveq #$2, d3 */
        }
    }
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[3]);      /* 0x040BB4 move.w d3, d7 */
    /* 0x040BB6 move.l $8(a4), d0 ; 0x040BBA move.l $c(a4), d1 ; 0x040BBE moveq #$0, d5 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = 0u;

    if (rd8(m, a4 + 0x8Au) != 0u) {                     /* 0x040BC0 bne.w $40b32 */
        d5w = rd16(m, a4 + 0x62u);                      /* 0x040B32 move.w $62(a4), d5 */
        r->d[5] = set_word(r->d[5], d5w);
        a0 = 0x000C0E5Cu;                               /* 0x040B36 lea.l $c0e5c.l, a0 */
    } else if (rd16(m, a4 + 0x76u) != 0u) {             /* 0x040BC8 bne.w $40b40 */
        d5w = (uint16_t)(rd16(m, a4 + 0x76u) & 0x0007u); /* 0x040B40..0x040B44 */
        r->d[5] = set_word(r->d[5], d5w);
        if ((int16_t)d5w >= 4) {                        /* 0x040B48 bmi.b $40b50 */
            r->d[5] = 4u;                               /* 0x040B4E moveq #$4, d5 */
        }
        a0 = 0x000C0E86u;                               /* 0x040B50 lea.l $c0e86.l, a0 */
    } else {
        /* 0x040BD0 move.b $38(a4), d5 ; addq.b #$8 ; lsr.b #$4 ; lea.l $c0eda.l, a0 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);
        r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] + 8u));
        r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] >> 4));
        a0 = 0x000C0EDAu;
    }

    /* 0x040BDE move.l d7, -(a7) ; 0x040BE0 jsr $2db44.l */
    r->a[0] = a0;
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x00040BE6u);
    Gl_02DB44(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x040BE6 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x040BEA */
    r->d[7] = rd32(m, r->a[7]);                         /* 0x040BEE move.l (a7)+, d7 */
    r->a[7] += 4u;
    /* 0x040BF0 move.l d0, d2 ; 0x040BF2 move.l d1, d6 ; 0x040BF4 addi.w #$100, d6 */
    r->d[2] = r->d[0];
    r->d[6] = r->d[1];
    d1w = (uint16_t)((uint16_t)r->d[6] + 0x0100u);
    r->d[6] = set_word(r->d[6], d1w);
    if (d1w > 0x0200u) {
        return sCull40D6A(m, r);                        /* 0x040BFC bhi.w $40d6a (cull) */
    }
    d0w = (uint16_t)((uint16_t)r->d[2] + 0x00D8u);      /* 0x040C00 addi.w #$d8, d2 */
    r->d[2] = set_word(r->d[2], d0w);
    if (d0w > 0x01B0u) {
        return sCull40D6A(m, r);                        /* 0x040C08 bhi.w $40d6a (cull) */
    }

    /* 0x040C0C movem.l d3-d7/a0, -(a7) ; 0x040C10 jsr $30738.l */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x00040C16u);
    Gl_030738(m, r);
    r->d[3] = rd32(m, r->a[7]);                         /* 0x040C16 movem.l (a7)+, d3-d7/a0 */
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;

    /* 0x040C1A move.l $8(a4), d0 ; 0x040C1E move.l $c(a4), d1 ;
       0x040C22 moveq #$0, d2 ; 0x040C24 jsr $2b310.l */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;
    push_long(m, r, 0x00040C2Au);
    Gl_02B310(m, r);

    /* 0x040C2A move.w -$5cf0(a5), d1 ; 0x040C2E move.w $6c(a4), d0 ; 0x040C32 bmi.b $40c48 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u));
    d0w = rd16(m, a4 + 0x6Cu);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {
        r->a[7] += 4u;                                  /* 0x040C48 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x000Cu)); /* 0x040C34 andi.w #$c, d1 */
    if ((uint16_t)r->d[1] == 0u) {                      /* 0x040C38 bne.w $40cca */
        r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7F08u)); /* 0x040C3C */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0003u)); /* 0x040C40 */
        if ((uint16_t)r->d[1] != 0u) {
            r->a[7] += 4u;                              /* 0x040C48 rts */
            return 0;
        }
    }
    /* 0x040CCA blink/shadow-spawn tail (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x040A8C: alternate 0x0409BA-style tail -- collision test 0x030798,
 * frame advance via 0x040DBC (with D3-D6/A0 preserved), 0x02B310 projection,
 * 0x03058A, then the on-screen Z flag at A4+0xD0. */
static int sBody40A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint8_t b;

    push_long(m, r, 0x040A92u);                                    /* 0x040A8C jsr 0x030798 */
    if (Gl_030798(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);       /* 0x040A92 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                               /* 0x040A94 beq */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);   /* 0x040A96 sub.w */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) return -1;                             /* 0x040A9A -> 0x040D74 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                      /* 0x040A9E/0x040AA2 */
            wr16(m, a4 + 0x3Au, 1u);                               /* 0x040AA4 */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040AAA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);       /* 0x040AAE */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x040AB2 bmi */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) - 1u);            /* 0x040AB4 subq.w */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                    /* 0x040AB6 */
        if ((int16_t)(r->d[0] & 0xFFFFu) >= 0)                     /* 0x040ABA bmi */
            r->d[3] = 2u;                                          /* 0x040ABC moveq #2 */
    }
    b = (uint8_t)(rd8(m, a4 + 0x6Au) + 8u);                        /* 0x040ABE/0x040AC2 */
    w = (uint16_t)((r->d[5] & 0xFF00u) | b);
    w = (uint16_t)((int16_t)w >> 4);                               /* 0x040AC4 asr.w #$4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(w & 0x000Fu);   /* 0x040AC6 andi.w #$f */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040ACA */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040ACE */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040AD2 */
    r->a[0] = 0x000C0EA4u;                                         /* 0x040AD6 lea */

    push_long(m, r, 0x040AE2u);                                    /* 0x040ADC jsr 0x029BD8 */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                        /* 0x040AE2 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                        /* 0x040AE6 */
    push_long(m, r, r->a[0]);                                      /* 0x040AEA movem.l d3-d6/a0,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x040AF2u);                                    /* 0x040AEE jsr 0x040DBC */
    if (Gl_040DBC(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7] + 0u);                               /* 0x040AF2 movem.l (a7)+ */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);         /* 0x040AF6 move.b d4,d7 */
    r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x040AF8 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x040AFC */
    r->d[2] = rd32(m, a4 + 0x10u);                                 /* 0x040B00 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x040B04 */
    push_long(m, r, 0x040B0Eu);                                    /* 0x040B08 jsr 0x02B310 */
    if (Gl_02B310(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x040B0E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x040B12 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu);         /* 0x040B16 move.b d7,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;                        /* 0x040B18 move.w #6,d2 */
    push_long(m, r, 0x040B22u);                                    /* 0x040B1C jsr 0x03058A */
    if (Gl_03058A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x3Cu);                                 /* 0x040B22 */
    r->d[0] = r->d[0] & 0xFF00FF00u;                               /* 0x040B26 andi.l */
    wr8(m, a4 + 0xD0u, (r->d[0] == 0u) ? 0x00u : 0xFFu);           /* 0x040B2C sne.b */
    r->a[7] += 4u;                                                 /* 0x040B30 rts */
    return 0;
}

int Gl_040272(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0v, d2;

    /* 0x040272 moveq #$0, d0 ; 0x040274 move.b $6a(a4), d0 */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x006Au);
    d0v = r->d[0];
    /* 0x040278 cmpi.w #$30, d0 ; 0x04027C bhi.b $40286 */
    if ((uint16_t)d0v <= 0x0030u) {
        /* 0x04027E tst.b $d0(a4) ; 0x040282 bne.w $4063c */
        if (rd8(m, a4 + 0x00D0u) != 0u) {
            return Gl_04063C(m, r);                     /* tail jump */
        }
    }
    /* 0x040286 tst.b $d0(a4) ; 0x04028A bne.w $4078c */
    if (rd8(m, a4 + 0x00D0u) != 0u) {
        return Gl_04078C(m, r);                         /* tail jump */
    }
    /* 0x04028E addq.b #$1, d0 ; 0x040290 move.b d0, $6a(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(d0v + 1u);
    wr8(m, a4 + 0x006Au, (uint8_t)r->d[0]);
    /* 0x040294 cmpi.w #$80, d0 ; 0x040298 bmi.w $402f2 (d0 - 0x80 negative) */
    if ((uint16_t)r->d[0] >= 0x0080u) {
        /* ---- 0x04029C: launch ---- */
        /* 0x04029C move.l $64(a4), d0 ; 0x0402A0 neg.l d0 ; 0x0402A2 asr.l #$1, d0 ;
           0x0402A4 move.l d0, d1 ; 0x0402A6 asr.l #$1, d1 ; 0x0402A8 add.l d1, d0 ;
           0x0402AA move.l d0, $1c(a4) */
        r->d[0] = 0u - rd32(m, a4 + 0x0064u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);
        r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1);
        r->d[0] = r->d[0] + r->d[1];
        wr32(m, a4 + 0x001Cu, r->d[0]);
        /* 0x0402AE move.l #$40352, $4(a4) ; 0x0402B6 move.w #$1c, $46(a4) */
        wr32(m, a4 + 0x0004u, 0x00040352u);
        wr16(m, a4 + 0x0046u, 0x001Cu);
        /* 0x0402BC tst.b $40(a4) ; 0x0402C0 beq.b $402c8 ; 0x0402C2 move.w #$3c, $46(a4) */
        if (rd8(m, a4 + 0x0040u) != 0u) {
            wr16(m, a4 + 0x0046u, 0x003Cu);
        }
        /* 0x0402C8 move.w #$6, $88(a4) */
        wr16(m, a4 + 0x0088u, 0x0006u);
        /* 0x0402CE move.w #$c000, d0 ; 0x0402D2 move.w d0, $38(a4) ; 0x0402D6 move.w d0, $60(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xC000u;
        wr16(m, a4 + 0x0038u, 0xC000u);
        wr16(m, a4 + 0x0060u, 0xC000u);
        /* 0x0402DA moveq #$0, d0 ; 0x0402DC move.l d0, $10(a4) ; 0x0402E0 move.l d0, $20(a4) */
        r->d[0] = 0u;
        wr32(m, a4 + 0x0010u, 0u);
        wr32(m, a4 + 0x0020u, 0u);
        /* 0x0402E4 jsr $3a8ea.l */
        push_long(m, r, 0x000402EAu);
        sSub3A8EA(m, r);
        /* 0x0402EA move.l a1, $78(a4) */
        wr32(m, a4 + 0x0078u, r->a[1]);
        /* 0x0402EE jmp $40b5a(pc) */
        return sBody40B5A(m, r);
    }

    /* ---- 0x0402F2: wrap the +0x10 / +0x18 velocities ---- */
    /* 0x0402F2 move.l $10(a4), d2 ; 0x0402F6 move.b $6a(a4), d0 ; 0x0402FA jsr $9e5e.l */
    d2 = rd32(m, a4 + 0x0010u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x006Au);
    push_long(m, r, 0x00040300u);
    sAng9E5E(m, r);
    /* 0x040300 addi.l #$4000, d0 ; 0x040306 subi.l #$100, d0 ; 0x04030C bpl.b $40310 ;
       0x04030E moveq #$0, d0 */
    r->d[0] = r->d[0] + 0x00004000u;
    r->d[0] = r->d[0] - 0x00000100u;
    if ((int32_t)r->d[0] < 0) {
        r->d[0] = 0u;
    }
    /* 0x040310 move.l d0, $10(a4) ; 0x040314 sub.l d2, d0 ; 0x040316 move.l d0, $20(a4) */
    wr32(m, a4 + 0x0010u, r->d[0]);
    r->d[0] = r->d[0] - d2;
    wr32(m, a4 + 0x0020u, r->d[0]);
    /* 0x04031A move.l $c(a4), d2 ; 0x04031E move.b $6a(a4), d0 ; 0x040322 jsr $9e5e.l */
    d2 = rd32(m, a4 + 0x000Cu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x006Au);
    push_long(m, r, 0x00040328u);
    sAng9E5E(m, r);
    /* 0x040328 asr.l #$8, d0 ; 0x04032A move.l $64(a4), d1 ;
       0x04032E muls.w d1, d0 ; 0x040330 asr.l #$7, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);
    r->d[1] = rd32(m, a4 + 0x0064u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[1]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);
    /* 0x040332 move.l d0, d1 ; 0x040334 asr.l #$1, d1 ; 0x040336 add.l d1, d0 ;
       0x040338 add.l d0, $c(a4) */
    r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1);
    r->d[0] = r->d[0] + r->d[1];
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]);
    /* 0x04033C move.l $c(a4), d0 ; 0x040340 sub.l d2, d0 ; 0x040342 move.l d0, $1c(a4) */
    r->d[0] = rd32(m, a4 + 0x000Cu) - d2;
    wr32(m, a4 + 0x001Cu, r->d[0]);
    /* 0x040346 move.l $18(a4), d0 ; 0x04034A add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    /* 0x04034E jmp $40a8c(pc) */
    return sBody40A8C(m, r);
}
