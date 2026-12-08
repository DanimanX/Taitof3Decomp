/* ROM 0x03ECC2: mid-air state -- while A4+0xD0 is clear it checks whether the
 * object has fallen to A4+0xC <= 0x5800: if it has, it switches to state
 * 0x03ECDE and runs it; otherwise the 0x03ED1C tail keeps aiming. When
 * A4+0xD0 is set the object switches to the 0x03F11E death dive.
 */
#include "gl_auto.h"
/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x030798: count how many of the object's collision layers are active.
 * D1.w = 0x10 per set bit of A4+0x3C (table A5+0x4648, stride 0x1C0) plus
 * 0x10 per set bit of A4+0x3E (table A5+0x5448); a layer counts only when
 * its word is non-zero and A5-0x34EE is set. A0 = A4+0x3C, A1 past the loops. */
static void sub_030798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint16_t d1 = 0;
    uint8_t d3;

    r->a[0] = a0;                                                      /* 0x030798 lea.l $3c(a4), a0 */
    r->d[1] = 0u;                                                      /* 0x03079C moveq #$0, d1 */
    d3 = rd8(m, a0);                                                   /* 0x03079E move.b (a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                    /* 0x0307A0 beq.b $307c6 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x4648u;                             /* 0x0307A2 lea.l $4648(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307A6 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307A8 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307AA btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307AE tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307B2 tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307B8 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307BC lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307C0 addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307C2 cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    d3 = rd8(m, a0 + 2u);                                              /* 0x0307C6 move.b $2(a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                    /* 0x0307CA beq.b $307f0 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x5448u;                             /* 0x0307CC lea.l $5448(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307D0 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307D2 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307D4 btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307D8 tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307DC tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307E2 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307E6 lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307EA addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307EC cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    /* 0x0307F0 tst.w d1 (flags only) ; 0x0307F2 rts */
    r->a[7] += 4u;
}

/* ROM 0x03F6C6: free the object (0x030880 pushes A0 = A4+0x3C, 0x030884 runs
 * the release) and clear its type word. */
static void sub_3F6C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = a4 + 0x3Cu;                                              /* 0x03F6C6 jsr $30880: lea.l $3c(a4), a0 */
    push_long(m, r, 0x03F6CCu);
    Gl_030884(m, r);
    wr16(m, a4, 0u);                                                   /* 0x03F6CC clr.w (a4) */
    r->a[7] += 4u;                                                     /* 0x03F6CE rts */
}

static int sub_3F2E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[7] = 0u;                                                      /* 0x03F2E8 moveq #$0, d7 */
    wr16(m, a4 + 0xCCu, (uint16_t)(rd16(m, a4 + 0xCCu) + 1u));         /* 0x03F2EA addq.w #$1, $cc(a4) */
    if ((rd16(m, a4 + 0xCCu) & 7u) == 0u) {                            /* 0x03F2EE..0x03F2F6 move.w ; andi.w #$7 ; bne */
        uint32_t a1 = rd32(m, a4 + 0x78u);

        r->a[1] = a1;                                                  /* 0x03F2F8 movea.l $78(a4), a1 */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x03F2FC move.l $8(a4), d0 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                                 /* 0x03F300 move.l $c(a4), d1 */
        r->d[2] = rd32(m, a1 + 0x08u);                                 /* 0x03F304 move.l $8(a1), d2 */
        r->d[3] = rd32(m, a1 + 0x0Cu);                                 /* 0x03F308 move.l $c(a1), d3 */
        push_long(m, r, 0x03F312u);                                    /* 0x03F30C jsr $afa4.l */
        Gl_00AFA4(m, r);
        wr8(m, a4 + 0xC0u, (uint8_t)r->d[0]);                          /* 0x03F312 move.b d0, $c0(a4) */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[1]);                        /* 0x03F316 move.w d1, $c2(a4) */
    }

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0xC0u);            /* 0x03F31A move.b $c0(a4), d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[2];              /* 0x03F31E move.b d2, d4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0580u;                       /* 0x03F320 move.w #$580, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u);           /* 0x03F324 move.w $62(a4), d0 */
    push_long(m, r, 0x03F32Eu);                                        /* 0x03F328 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x62u, (uint16_t)r->d[0]);                            /* 0x03F32E move.w d0, $62(a4) */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0xCCu) & 7u); /* 0x03F332..0x03F33A beq.b $3f342 */
    if ((uint16_t)r->d[1] != 0u) {
        uint8_t b;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[0] & 0xFFFFu) >> 8); /* 0x03F33C asr.w #$8, d0 */
        b = (uint8_t)((uint8_t)r->d[0] - (uint8_t)r->d[4]);            /* 0x03F33E sub.b d4, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (b == 0u ? 0xFFu : 0x00u); /* 0x03F340 seq.b d7 */
    }

    r->a[7] += 4u;                                                     /* 0x03F342 rts */
    return 0;
}
static int sub_3F2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], d2 = r->d[2], u;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6];             /* 0x03F2B2 move.w d6, d0 */
    push_long(m, r, 0x03F2BAu);                                        /* 0x03F2B4 jsr $9e5e.l */
    sub_9E5E(m, r);
    u = (uint32_t)r->d[0] << 6;                                        /* 0x03F2BA asl.l #$6, d0 */
    r->d[0] = (u << 16) | (u >> 16);                                   /* 0x03F2BC swap d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03F2BE muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x03F2C0 asr.l #$4, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x03F2C2 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03F2C6 asr.l #$6, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x03F2C8 add.l d0, $18(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6];             /* 0x03F2CC move.w d6, d0 */
    push_long(m, r, 0x03F2D4u);                                        /* 0x03F2CE jsr $9e4e.l */
    sub_9E4E(m, r);
    u = (uint32_t)r->d[0] << 6;                                        /* 0x03F2D4 asl.l #$6, d0 */
    r->d[0] = (u << 16) | (u >> 16);                                   /* 0x03F2D6 swap d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)d2); /* 0x03F2D8 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x03F2DA asr.l #$4, d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x03F2DC sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03F2E0 asr.l #$6, d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x03F2E2 add.l d0, $1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03F2A0 move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03F2A4 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03F2A8 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03F2AC add.l d0, $c(a4) */

    r->a[7] += 4u;                                                     /* 0x03F2B0 rts */
    return 0;
}
static int sub_3F4EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03F4F0u);                                        /* 0x03F4EA jsr $25632.l */
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1];             /* 0x03F4F0 move.w d1, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x03F4F2 beq.b $3f50c */
        uint16_t w;

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x03F4F4 andi.w #$3fff, d0 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);       /* 0x03F4F8 sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                     /* 0x03F4FC bmi.w $3f69e */
            r->d[0] = 0x00000100u;                                     /* 0x03F69E move.l #$100, d0 -- 0x01F24/0x03AEBC missing */
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {                        /* 0x03F500 tst.w $3a(a4) ; 0x03F504 bpl.b $3f50c */
            wr16(m, a4 + 0x3Au, 1u);                                   /* 0x03F506 move.w #$1, $3a(a4) */
        }
    }

    push_long(m, r, 0x03F512u);                                        /* 0x03F50C jsr $30798.l */
    sub_030798(m, r);
    wr8(m, a4 + 0xD0u, (uint32_t)r->d[1] != 0u ? 0xFFu : 0x00u);       /* 0x03F512 tst.l d1 ; 0x03F514 sne.b $d0(a4) */
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x03F518 tst.w d1 ; 0x03F51A bne.w $3f6fe */
        r->d[0] = 0x00000100u;                                         /* 0x03F6FE move.l #$100, d0 -- 0x0308B8 missing */
        return -1;
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F51E move.w $46(a4), d3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x3Au);           /* 0x03F522 move.w $3a(a4), d0 */
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                           /* 0x03F526 bmi.b $3f532 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] - 1u);  /* 0x03F528 subq.w #$1, d0 */
        wr16(m, a4 + 0x3Au, (uint16_t)r->d[0]);                        /* 0x03F52A move.w d0, $3a(a4) */
        if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                        /* 0x03F52E bmi.b $3f532 */
            /* fall through */
        } else {
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;                    /* 0x03F530 moveq #$2, d3 */
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[3];             /* 0x03F532 move.w d3, d7 */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F534 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F538 move.l $c(a4), d1 */
    r->d[5] = 0u;                                                      /* 0x03F53C moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x03F53E move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F542 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x03F544 lsr.b #$4, d5 */
    r->a[0] = 0x000C0C10u;                                             /* 0x03F546 lea.l $c0c10.l, a0 */
    push_long(m, r, r->d[7]);                                          /* 0x03F54C movem.l d7, -(a7) */
    push_long(m, r, 0x03F556u);                                        /* 0x03F550 jsr $2db44.l */
    Gl_02DB44(m, r);
    r->d[7] = rd32(m, r->a[7]);                                        /* 0x03F556 movem.l (a7)+, d7 */
    r->a[7] += 4u;

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x03F55A move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                            /* 0x03F55E move.w d1, $26(a4) */
    r->d[2] = r->d[0];                                                 /* 0x03F562 move.l d0, d2 */
    r->d[6] = r->d[1];                                                 /* 0x03F564 move.l d1, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] + 0x100u);  /* 0x03F566 addi.w #$100, d6 */
    if ((uint16_t)r->d[6] > 0x0200u) {                                 /* 0x03F56A cmpi.w #$200 ; 0x03F56E bhi.w $3f6c6 */
        sub_3F6C6(m, r);
        return 0;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] + 0xD8u);   /* 0x03F572 addi.w #$d8, d2 */
    if ((uint16_t)r->d[2] > 0x01B0u) {                                 /* 0x03F576 cmpi.w #$1b0 ; 0x03F57A bhi.w $3f6c6 */
        sub_3F6C6(m, r);
        return 0;
    }

    push_movem(m, r, 0x01F8u);                                         /* 0x03F57E movem.l d3-d7/a0, -(a7) */
    push_long(m, r, 0x03F588u);                                        /* 0x03F582 jsr $30738.l */
    Gl_030738(m, r);
    {
        r->d[3] = rd32(m, r->a[7]);                                    /* 0x03F588 movem.l (a7)+, d3-d7/a0 */
        r->d[4] = rd32(m, r->a[7] + 4u);
        r->d[5] = rd32(m, r->a[7] + 8u);
        r->d[6] = rd32(m, r->a[7] + 12u);
        r->d[7] = rd32(m, r->a[7] + 16u);
        r->a[0] = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F58C move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F590 move.l $c(a4), d1 */
    r->d[2] = 0u;                                                      /* 0x03F594 moveq #$0, d2 */
    push_long(m, r, 0x03F59Cu);                                        /* 0x03F596 jsr $2b310.l */
    Gl_02B310(m, r);

    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)r->d[7];             /* 0x03F59C move.w d7, d3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x74u);           /* 0x03F59E move.w $74(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)(r->d[0] & 0xFFFFu) >> 2); /* 0x03F5A2 asr.w #$2, d0 */
    r->d[0] = rd32(m, 0x03F5D6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x03F5A4 move.l (pc,d0.w*4), d0 */
    r->a[0] = r->d[0];                                                 /* 0x03F5AA movea.l d0, a0 */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F5AC move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F5B0 move.l $c(a4), d1 */
    r->d[5] = 0u;                                                      /* 0x03F5B4 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u);            /* 0x03F5B6 move.b $62(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F5BA addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x03F5BC lsr.b #$4, d5 */
    push_long(m, r, 0x03F5C4u);                                        /* 0x03F5BE jsr $2db44.l */
    Gl_02DB44(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F5C4 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F5C8 move.l $c(a4), d1 */
    r->d[2] = 0u;                                                      /* 0x03F5CC moveq #$0, d2 */
    push_long(m, r, 0x03F5D4u);                                        /* 0x03F5CE jsr $2b310.l */
    Gl_02B310(m, r);

    /* 0x03F5D4 bra.b $3f5e6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x5CF0u);  /* 0x03F5E6 move.w -$5cf0(a5), d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au);           /* 0x03F5EA move.w $6a(a4), d0 */
    if ((r->d[0] & 0x8000u) != 0u) {                                   /* 0x03F5EE bmi.b $3f604 */
        r->a[7] += 4u;                                                 /* 0x03F604 rts */
        return 0;
    }
    if ((r->d[1] & 0x08u) != 0u) {                                     /* 0x03F5F0 btst.b #$3, d1 ; 0x03F5F4 bne.b $3f5fe */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 7u);  /* 0x03F5FE andi.w #$7, d0 */
        if ((uint16_t)r->d[0] != 0u) {                                 /* 0x03F602 beq.b $3f606 */
            r->a[7] += 4u;                                             /* 0x03F604 rts */
            return 0;
        }
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x0Fu); /* 0x03F5F6 andi.w #$f, d0 */
        if ((uint16_t)r->d[0] != 0u) {                                 /* 0x03F5FA beq.b $3f606 */
            r->a[7] += 4u;                                             /* 0x03F5FC rts */
            return 0;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);           /* 0x03F606 move.w $24(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0x60u);   /* 0x03F60A addi.w #$60, d0 */
    if ((uint16_t)r->d[0] > 0x00C0u) {                                 /* 0x03F60E cmpi.w #$c0 ; 0x03F612 bhi.b $3f604 */
        r->a[7] += 4u;                                                 /* 0x03F604 rts */
        return 0;
    }

    r->d[5] = 0u;                                                      /* 0x03F614 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u);            /* 0x03F616 move.b $62(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F61A addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] & 0x00F0u); /* 0x03F61C andi.w #$f0, d5 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[5];             /* 0x03F620 move.w d5, d0 */
    push_long(m, r, 0x03F628u);                                        /* 0x03F622 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);                       /* 0x03F628 asr.l #$2, d0 */
    r->d[2] = r->d[0];                                                 /* 0x03F62A move.l d0, d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);                       /* 0x03F62C asr.l #$1, d2 */
    r->d[0] += r->d[2];                                                /* 0x03F62E add.l d2, d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F630 move.l $c(a4), d1 */
    r->d[1] += r->d[0];                                                /* 0x03F634 add.l d0, d1 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[5];             /* 0x03F636 move.w d5, d0 */
    push_long(m, r, 0x03F63Eu);                                        /* 0x03F638 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);                       /* 0x03F63E asr.l #$2, d0 */
    r->d[2] = r->d[0];                                                 /* 0x03F640 move.l d0, d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);                       /* 0x03F642 asr.l #$1, d2 */
    r->d[0] += r->d[2];                                                /* 0x03F644 add.l d2, d0 */
    r->d[0] += rd32(m, a4 + 0x08u);                                    /* 0x03F646 add.l $8(a4), d0 */

    r->a[1] = rd32(m, a4 + 0x78u);                                     /* 0x03F64A movea.l $78(a4), a1 */
    r->d[6] = r->d[0];                                                 /* 0x03F64E move.l d0, d6 */
    r->d[7] = r->d[1];                                                 /* 0x03F650 move.l d1, d7 */
    r->d[2] = rd32(m, r->a[1] + 0x08u);                                /* 0x03F652 move.l $8(a1), d2 */
    r->d[3] = rd32(m, r->a[1] + 0x0Cu);                                /* 0x03F656 move.l $c(a1), d3 */
    push_long(m, r, 0x03F660u);                                        /* 0x03F65A jsr $b7b6.l */
    Gl_00B7B6(m, r);

    if ((int8_t)rd8(m, a4 + 0x62u) < 0) {                              /* 0x03F660 tst.b $62(a4) ; 0x03F664 bpl.b $3f68c */
        if (rd8(m, a4 + 0x62u) != 0x80u) {                             /* 0x03F666 cmpi.b #$80 ; 0x03F66C beq.b $3f68c */
            if ((int16_t)(r->d[1] & 0xFFFFu) >= 0x40) {                /* 0x03F66E cmpi.w #$40, d1 ; 0x03F672 bmi.b $3f604 */
                r->d[0] = r->d[6];                                     /* 0x03F674 move.l d6, d0 */
                r->d[1] = r->d[7];                                     /* 0x03F676 move.l d7, d1 */
                r->d[4] = 1u;                                          /* 0x03F678 moveq #$1, d4 */
                if (rd8(m, 0x408000u - 0x34EFu) != 0u) {               /* 0x03F67A tst.b -$34ef(a5) ; 0x03F67E beq.b $3f68a */
                    r->a[0] = a4 + 0x08u;                              /* 0x03F680 lea.l $8(a4), a0 */
                    push_long(m, r, 0x03F68Au);                        /* 0x03F684 jsr $3c830.l */
                    return -1;                                         /* 0x03C830 not translated */
                }
                r->a[7] += 4u;                                         /* 0x03F68A rts */
                return 0;
            }
            r->a[7] += 4u;                                             /* 0x03F604 rts */
            return 0;
        }
    }

    /* 0x03F68C */
    if ((rd8(m, 0x408000u - 0x7F07u) & 1u) != 0u) {                    /* 0x03F68C btst.b #$0, -$7f07(a5) ; 0x03F692 bne.w $3f604 */
        r->a[7] += 4u;                                                 /* 0x03F604 rts */
        return 0;
    }
    if ((int16_t)(r->d[1] & 0xFFFFu) >= 0xA0) {                        /* 0x03F696 cmpi.w #$a0, d1 ; 0x03F69A bmi.b $3f674 */
        r->a[7] += 4u;                                                 /* 0x03F69C rts */
        return 0;
    }
    r->d[0] = r->d[6];                                                 /* 0x03F674 move.l d6, d0 */
    r->d[1] = r->d[7];                                                 /* 0x03F676 move.l d7, d1 */
    r->d[4] = 1u;                                                      /* 0x03F678 moveq #$1, d4 */
    if (rd8(m, 0x408000u - 0x34EFu) == 0u) {                           /* 0x03F67A tst.b -$34ef(a5) ; 0x03F67E beq.b $3f68a */
        r->a[7] += 4u;                                                 /* 0x03F68A rts */
        return 0;
    }
    r->a[0] = a4 + 0x08u;                                              /* 0x03F680 lea.l $8(a4), a0 */
    push_long(m, r, 0x03F68Au);                                        /* 0x03F684 jsr $3c830.l */
    return -1;                                                         /* 0x03C830 not translated */
}

/* ROM 0x03ED90..0x03EDB4: common tail -- turn the facing +0x38 toward +0x60
 * by at most 0x500, ease the velocity and run the sprite tail 0x03F4EA. */
static int sub_3ED90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03ED90 move.b $60(a4), d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0500u;                       /* 0x03ED94 move.w #$500, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);           /* 0x03ED98 move.w $38(a4), d0 */
    push_long(m, r, 0x03EDA2u);                                        /* 0x03ED9C jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                            /* 0x03EDA2 move.w d0, $38(a4) */
    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03EDA6 move.l $64(a4), d2 */
    r->d[6] = 0u;                                                      /* 0x03EDAA moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03EDAC move.b $60(a4), d6 */
    push_long(m, r, 0x03EDB4u);                                        /* 0x03EDB0 jsr $3f2b2(pc) */
    sub_3F2B2(m, r);
    return sub_3F4EA(m, r);                                            /* 0x03EDB4 jmp $3f4ea(pc) */
}


/* ROM 0x03ED48: aiming state 1 (see 0x03ED48). Entered by `bra 0x3ed48`. */
static int sub_3ED48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03ED4Cu);                                        /* 0x03ED48 jsr $3f2e8(pc) */
    if (sub_3F2E8(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x03ED4C move.l $1c(a4), d0 */
    if ((int32_t)r->d[0] < 0)                                          /* 0x03ED50 bmi.b $3ed90 */
        return sub_3ED90(m, r);

    wr32(m, a4 + 0x04u, 0x0003ED6Au);                                  /* 0x03ED52 move.l #$3ed6a, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x64u);                                     /* 0x03ED5A move.l $64(a4), d0 */
    r->d[1] = r->d[0];                                                 /* 0x03ED5E move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                       /* 0x03ED60 asr.l #$1, d1 */
    r->d[0] += r->d[1];                                                /* 0x03ED62 add.l d1, d0 */
    wr32(m, a4 + 0x64u, r->d[0]);                                      /* 0x03ED64 move.l d0, $64(a4) */
    return sub_3ED90(m, r);                                            /* 0x03ED68 bra.b $3ed90 */
}

/* ROM 0x03ED1C: shared tail -- 0x03F2E8 turn, 0x03A982 facing ease with 0x200,
 * 0x03F2B2 velocity ease, 0x03F4EA draw. */
static int sub_3ED1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03ED20u);                                        /* 0x03ED1C jsr $3f2e8(pc) */
    if (sub_3F2E8(m, r) < 0)
        return -1;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03ED20 move.b $60(a4), d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;                       /* 0x03ED24 move.w #$200, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);           /* 0x03ED28 move.w $38(a4), d0 */
    push_long(m, r, 0x03ED32u);                                        /* 0x03ED2C jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                            /* 0x03ED32 move.w d0, $38(a4) */
    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03ED36 move.l $64(a4), d2 */
    r->d[6] = 0u;                                                      /* 0x03ED3A moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03ED3C move.b $60(a4), d6 */
    push_long(m, r, 0x03ED44u);                                        /* 0x03ED40 jsr $3f2b2(pc) */
    sub_3F2B2(m, r);
    return sub_3F4EA(m, r);                                            /* 0x03ED44 jmp $3f4ea(pc) */
}

static int sub_3ECDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x0Cu);                                 /* 0x03ECDE move.l $c(a4), d0 */

    r->d[0] = d0;
    if ((int32_t)d0 >= 0) {                                            /* 0x03ECE2 bmi.b $3ecf6 */
        uint32_t a1 = rd32(m, a4 + 0x78u);
        uint32_t diff;

        r->a[1] = a1;                                                  /* 0x03ECE4 movea.l $78(a4), a1 */
        r->d[1] = rd32(m, a1 + 0x0Cu);                                 /* 0x03ECE8 move.l $c(a1), d1 */
        diff = d0 - r->d[1];                                           /* 0x03ECEC sub.l d1, d0 */
        r->d[0] = diff;
        if (diff > 0x4800u) {                                          /* 0x03ECEE subi.l #$4800 ; 0x03ECF4 bhi.b $3ed1c */
            r->d[0] = diff - 0x4800u;
            return sub_3ED1C(m, r);
        }
        r->d[0] = diff - 0x4800u;
    }

    wr32(m, a4 + 0x04u, 0x0003ED48u);                                  /* 0x03ECF6 move.l #$3ed48, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03ECFE move.b $60(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u); /* 0x03ED02 addi.b #$80, d0 */
    wr8(m, a4 + 0x60u, (uint8_t)r->d[0]);                              /* 0x03ED06 move.b d0, $60(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x40u); /* 0x03ED0A subi.b #$40, d0 */
    if ((r->d[0] & 0x80u) != 0u) {                                     /* 0x03ED0E bmi.b $3ed16 */
        wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) + 4u));        /* 0x03ED16 addq.b #$4, $60(a4) */
    } else {
        wr8(m, a4 + 0x60u, (uint8_t)(rd8(m, a4 + 0x60u) - 4u));        /* 0x03ED10 subq.b #$4, $60(a4) */
    }
    return sub_3ED48(m, r);                                            /* 0x03ED14/0x03ED1A bra.b $3ed48 */
}

/* ROM 0x03F72E: shadow/after-image -- when A4+0xF2 is set, queue one shadow
 * sprite at the object position shifted by the band-scaled offset table, with
 * the tile list A4+0xE0. Returns -1 once A4+0xF2 is set (0x047E32 missing). */
static int sub_3F72E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xF2u) == 0u) {                                    /* 0x03F72E tst.b $f2(a4) ; 0x03F732 beq.b $3f774 */
        r->a[7] += 4u;                                                 /* 0x03F774 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);            /* 0x03F734 move.b $6e(a4), d0 */
    {
        uint8_t b = (uint8_t)((uint8_t)r->d[0] - 8u);                  /* 0x03F738 subq.b #$8, d0 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if ((b & 0x80u) != 0u) {                                       /* 0x03F73A bpl.b $3f744 */
            r->d[5] = 0u;                                              /* 0x03F73C moveq #$0, d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | 0xF800u;               /* 0x03F73E move.w #$f800, d4 */
        } else {
            uint16_t idx;

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((int8_t)b >> 4); /* 0x03F744 asr.b #$4, d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x000Fu); /* 0x03F746 andi.w #$f, d0 */
            idx = (uint16_t)(r->d[0] & 0xFu);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x03F776u + (uint32_t)idx * 2u); /* 0x03F74A move.w (pc,d0.w*2), d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x03F796u + (uint32_t)idx * 2u); /* 0x03F750 move.w (pc,d0.w*2), d4 */
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F756 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F75A move.l $c(a4), d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F75E move.w $46(a4), d3 */
    r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];                     /* 0x03F762 ext.l d4 */
    r->d[1] += r->d[4];                                                /* 0x03F764 add.l d4, d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F766 move.l $10(a4), d2 */
    r->a[3] = a4 + 0xE0u;                                              /* 0x03F76A lea.l $e0(a4), a3 */

    push_long(m, r, 0x03F774u);                                        /* 0x03F76E jsr $47e32.l */
    return -1;                                                         /* 0x047E32 not translated */
}

static int sub_3F414(const f3mem_t *m, f3regs_t *r);

/* ROM 0x03F35A..0x03F434: shared sprite tail (entered from 0x03F344 and by the
 * `jmp 0x3f35a` at 0x03F45A). Returns -1 when it needs an untranslated part. */
/* ROM 0x03F344: main sprite/visibility tail of the 0x03EBA.. object states.
 * Counts the active collision layers (0x030798) -- a non-zero count destroys
 * the object (0x03F6D0) -- then projects and queues the sprite at 0xC0C10,
 * draws the lock-on cursor (0x03F72E) and the shadow, probes the target
 * (0x025B6A), recomputes the lock-on slot and clears A4+0xD2 on a hit. A4+D4
 * set also culls the object when it leaves the screen (0x03F6C6). */
static int sub_3F344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x03F34Au);                                        /* 0x03F344 jsr $30798.l */
    sub_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x03F34A tst.w d1 ; 0x03F34C bne.w $3f6d0 */
        r->d[0] = 0x00000100u;                                         /* 0x03F6D0 move.l #$100, d0 -- 0x0308B8/0x03AF72 missing */
        return -1;
    }

    r->d[5] = 0u;                                                      /* 0x03F350 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x03F352 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x03F356 addq.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] >> 4); /* 0x03F358 lsr.b #$4, d5 */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F35A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F35E move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F362 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F366 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C10u;                                             /* 0x03F36A lea.l $c0c10.l, a0 */
    push_long(m, r, 0x03F376u);                                        /* 0x03F370 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x03F376 move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                            /* 0x03F37A move.w d1, $26(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x03F37E move.b d4, $44(a4) */

    push_movem(m, r, 0x0178u);                                         /* 0x03F382 movem.l d3-d6/a0, -(a7) */
    push_long(m, r, 0x03F38Au);                                        /* 0x03F386 jsr $3f72e(pc) */
    if (sub_3F72E(m, r) < 0)
        return -1;
    {
        r->d[3] = rd32(m, r->a[7]);                                    /* 0x03F38A movem.l (a7)+, d3-d6/a0 */
        r->d[4] = rd32(m, r->a[7] + 4u);
        r->d[5] = rd32(m, r->a[7] + 8u);
        r->d[6] = rd32(m, r->a[7] + 12u);
        r->a[0] = rd32(m, r->a[7] + 16u);
        r->a[7] += 20u;
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F38E move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F392 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F396 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F39A move.w $46(a4), d3 */
    push_long(m, r, 0x03F3A4u);                                        /* 0x03F39E jsr $2b310.l */
    Gl_02B310(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F3A4 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F3A8 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F3AC move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F3B0 move.w $46(a4), d3 */
    r->a[0] = 0x000C0C70u;                                             /* 0x03F3B4 lea.l $c0c70.l, a0 */
    push_long(m, r, 0x03F3C0u);                                        /* 0x03F3BA jsr $29bd8.l */
    Gl_029BD8(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03F3C0 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                                     /* 0x03F3C4 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                                     /* 0x03F3C8 move.l $10(a4), d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x03F3CC move.w $46(a4), d3 */
    push_long(m, r, 0x03F3D6u);                                        /* 0x03F3D0 jsr $2b310.l */
    Gl_02B310(m, r);

    if (rd8(m, a4 + 0xD2u) != 0u) {                                    /* 0x03F3D6 tst.b $d2(a4) ; 0x03F3DA beq.b $3f3f0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);       /* 0x03F3DC move.w $24(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);       /* 0x03F3E0 move.w $26(a4), d1 */
        push_long(m, r, 0x03F3EAu);                                    /* 0x03F3E4 jsr $25b6a.l */
        Gl_025B6A(m, r);
        /* 0x03F3EA bne.b $3f40c -- the Z flag is the callee's last tst.w
         * (0x025BB8/0x025BCA/0x025BD8); that exit flag is not modelled yet. */
        return -1;
    }

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x03F3F0 move.b $44(a4), d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 5u;                            /* 0x03F3F4 move.w #$5, d2 */
    push_long(m, r, 0x03F3FEu);                                        /* 0x03F3F8 jsr $3058a.l */
    Gl_03058A(m, r);
    r->d[2] = rd32(m, a4 + 0x3Cu);                                     /* 0x03F3FE move.l $3c(a4), d2 */
    r->d[2] &= 0xFF00FF00u;                                            /* 0x03F402 andi.l #$ff00ff00, d2 */
    wr8(m, a4 + 0xD0u, (uint16_t)r->d[2] != 0u ? 0xFFu : 0x00u);       /* 0x03F408 sne.b $d0(a4) */

    if (rd8(m, a4 + 0xD4u) == 0u) {                                    /* 0x03F40C tst.b $d4(a4) ; 0x03F410 bne.b $3f414 */
        r->a[7] += 4u;                                                 /* 0x03F412 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);           /* 0x03F414 move.w $24(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);           /* 0x03F418 move.w $26(a4), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] + 0xB0u);   /* 0x03F41C addi.w #$b0, d1 */
    if ((uint16_t)r->d[1] > 0x0160u)                                   /* 0x03F420 cmpi.w #$160 ; 0x03F424 bhi.w $3f6c6 */
        return -1;                                                     /* 0x03F6C6: 0x030880 not translated */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0xA0u);   /* 0x03F428 addi.w #$a0, d0 */
    if ((uint16_t)r->d[0] > 0x0140u)                                   /* 0x03F42C cmpi.w #$140 ; 0x03F430 bhi.w $3f6c6 */
        return -1;                                                     /* 0x03F6C6: 0x030880 not translated */

    r->a[7] += 4u;                                                     /* 0x03F434 rts */
    return 0;
}

int Gl_03ECC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0xD0u) != 0u) {                                    /* 0x03ECC2 tst.b $d0(a4) ; 0x03ECC6 bne.w $3f11e */
        wr32(m, a4 + 0x04u, 0x0003F13Au);                              /* 0x03F11E move.l #$3f13a, $4(a4) */
        r->d[0] = rd32(m, a4 + 0x64u);                                 /* 0x03F126 move.l $64(a4), d0 */
        wr32(m, a4 + 0x20u, 0u);                                       /* 0x03F12A clr.l $20(a4) */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                   /* 0x03F12E asr.l #$1, d0 */
        r->d[1] = r->d[0];                                             /* 0x03F130 move.l d0, d1 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                   /* 0x03F132 asr.l #$1, d1 */
        r->d[0] += r->d[1];                                            /* 0x03F134 add.l d1, d0 */
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + r->d[0]);            /* 0x03F136 add.l d0, $64(a4) */
        /* 0x03F13A: tune A4+0x20 (+/-0x40, clamped) and add it to A4+0x10 */
        if ((int32_t)rd32(m, a4 + 0x10u) >= 0x10000) {                  /* 0x03F13A cmpi.l #$10000, $10(a4) ; 0x03F142 bpl.b $3f158 */
            r->d[0] = rd32(m, a4 + 0x20u);                             /* 0x03F158 move.l $20(a4), d0 */
            if ((int32_t)r->d[0] <= 0)                                 /* 0x03F15C ble.b $3f16e */
                goto tail_3F16E;
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u);          /* 0x03F15E subi.l #$40, $20(a4) */
        } else {                                                       /* 0x03F144 */
            if ((int32_t)rd32(m, a4 + 0x20u) >= 0x200)                 /* 0x03F144 cmpi.l #$200, $20(a4) ; 0x03F14C bpl.b $3f166 */
                goto add_3F166;
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u);          /* 0x03F14E addi.l #$40, $20(a4) */
        }
    add_3F166:                                                         /* 0x03F0F4/0x03F166 */
        r->d[0] = rd32(m, a4 + 0x20u);                                 /* 0x03F166 move.l $20(a4), d0 */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);            /* 0x03F16A add.l d0, $10(a4) */
    tail_3F16E:
        r->d[2] = rd32(m, a4 + 0x64u);                                 /* 0x03F16E move.l $64(a4), d2 */
        r->d[6] = 0u;                                                  /* 0x03F172 moveq #$0, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);        /* 0x03F174 move.b $60(a4), d6 */
        push_long(m, r, 0x03F17Cu);                                    /* 0x03F178 jsr $3f2b2(pc) */
        sub_3F2B2(m, r);
        return sub_3F344(m, r);                                        /* 0x03F17C jmp $3f344(pc) */
    }

    if (rd32(m, a4 + 0x0Cu) > 0x5800u) {                               /* 0x03ECCA cmpi.l #$5800, $c(a4) ; 0x03ECD2 bhi.w $3ed1c */
        return sub_3ED1C(m, r);
    }
    wr32(m, a4 + 0x04u, 0x0003ECDEu);                                  /* 0x03ECD6 move.l #$3ecde, $4(a4) */
    return sub_3ECDE(m, r);                                            /* 0x03ECDE fall-through */
}
