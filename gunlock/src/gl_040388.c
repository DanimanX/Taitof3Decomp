/* ROM 0x040388: object state handler: count down +0x88; on expiry latch state 0x40404 (blink to
   0x100) and jump to the untranslated 0x404C0; otherwise step +0x76 and ease +0x1c toward +0xb4 /
   +0x18 toward +0xb0, integrate and run the 0x40B5A tick. */
#include "gl_auto.h"

static int a1_cull40D6A(const f3mem_t *m, f3regs_t *r);

/* ROM 0x009E5E: D0 = sign-extended word of the 0x9F76 byte-angle table indexed by D0.b. */
static int a1_ang9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                              /* 0x009E5E lea.l $116(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E66 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* ROM 0x009E4E: D0 = sign-extended word of the 0x9EF6 byte-angle table indexed by D0.b. */
static int a1_ang9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                              /* 0x009E4E lea.l $a6(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x009E56 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* ROM 0x40000-object physics tick reached by the state handlers' tail jmp: 0x40942 aims the
   0x18/0x1c velocity at angle D6 with speed D2, then 0x40930 integrates it into 0x8/0xc. */
static int a1_aim40942(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);     /* 0x040942 move.w d6, d0 */
    push_long(m, r, 0x0004094Au);                       /* 0x040944 jsr $9e5e.l */
    a1_ang9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x04094A asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x04094C muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x04094E asr.l #$6, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                     /* 0x040950 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x040954 asr.l #$5, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x040956 add.l d0, $18(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);     /* 0x04095A move.w d6, d0 */
    push_long(m, r, 0x00040962u);                       /* 0x04095C jsr $9e4e.l */
    a1_ang9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x040962 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[2]); /* 0x040964 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x040966 asr.l #$6, d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x040968 sub.l $1c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);        /* 0x04096C asr.l #$5, d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x04096E add.l d0, $1c(a4) */
    /* 0x040972 bra.b $40930: integrate the velocity into the position, then its rts. */
    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x040930 move.l $18(a4), d0 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);       /* 0x040934 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x040938 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04093C add.l d0, $c(a4) */
    r->a[7] += 4u;                                      /* 0x040940 rts */
    return 0;
}

/* ROM 0x409BA: per-frame object tick: hit points at +0x36, shot timer at +0x3a, pick the
   screen-anchor A0 from the 0x8a/+0x76/+0xd2 state, project via 0x29BD8, spawn via 0x2B310 and
   0x3058A, then cull when the projected position leaves the 0x1b0/0x200 window. */
static int a1_tick409BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0w, d1w, d3w, d5w;

    push_long(m, r, 0x000409C0u);                       /* 0x0409BA jsr $30798.l */
    Gl_030798(m, r);
    d1w = (uint16_t)r->d[1];                            /* 0x0409C0 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d1w);
    if (d1w != 0u) {                                    /* 0x0409C2 beq.b $409d8 */
        d0w = (uint16_t)(rd16(m, a4 + 0x36u) - d1w);    /* 0x0409C4 sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, d0w);
        if ((d0w & 0x8000u) != 0u) {
            return -1;                                  /* 0x0409C8 bmi.w $40d74 (needs 0x308B8/0x27CAE/0x3AF72) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {         /* 0x0409CC tst.w $3a(a4) ; 0x0409D0 bpl.b */
            wr16(m, a4 + 0x3Au, 1u);                    /* 0x0409D2 move.w #$1, $3a(a4) */
        }
    }

    /* 0x0409D8 move.w $46(a4), d3 ; 0x0409DC move.w $3a(a4), d0 */
    d3w = rd16(m, a4 + 0x46u);
    r->d[3] = set_word(r->d[3], d3w);
    d0w = rd16(m, a4 + 0x3Au);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                            /* 0x0409E0 bmi.b $409ec */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0409E2 subq.w #$1, d0 */
        wr16(m, a4 + 0x3Au, d0w);                       /* 0x0409E4 move.w d0, $3a(a4) */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {                        /* 0x0409E8 bmi.b $409ec */
            r->d[3] = 2u;                               /* 0x0409EA moveq #$2, d3 */
        }
    }

    if (rd8(m, a4 + 0x8Au) == 0u) {                     /* 0x0409EC tst.b $8a(a4) ; 0x0409F0 bne.w $40974 */
        if (rd16(m, a4 + 0x76u) == 0u) {                /* 0x0409F4 tst.w $76(a4) ; 0x0409F8 bne.w $40994 */
            a0 = 0x000C0EDAu;                           /* 0x0409FC lea.l $c0eda.l, a0 */
            r->d[5] = 0u;                               /* 0x040A02 moveq #$0, d5 */
            r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x040A04 move.b $38(a4), d5 */
            r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] + 8u)); /* 0x040A08 addq.b #$8, d5 */
            r->d[5] = set_word(r->d[5], (uint16_t)(uint8_t)((uint8_t)r->d[5] >> 4)); /* 0x040A0A lsr.b #$4, d5 */
        } else {
            /* 0x040994 move.w $76(a4), d5 ; 0x040998 andi.w #$7, d5 ; 0x04099C cmpi.w #$4 */
            d5w = (uint16_t)(rd16(m, a4 + 0x76u) & 0x0007u);
            r->d[5] = set_word(r->d[5], d5w);
            if ((int16_t)d5w >= 4) {                    /* 0x0409A0 bmi.b $409a4 */
                r->d[5] = 4u;                           /* 0x0409A2 moveq #$4, d5 */
            }
            if (rd8(m, a4 + 0xD2u) == 0u) {             /* 0x0409A4 tst.b $d2(a4) ; 0x0409A8 bne.b */
                a0 = 0x000C0E86u;                       /* 0x0409AA lea.l $c0e86.l, a0 */
            } else {
                a0 = 0x000C0F64u;                       /* 0x0409B2 lea.l $c0f64.l, a0 */
            }
        }
    } else {
        d5w = rd16(m, a4 + 0x62u);                      /* 0x04097A/0x040988 move.w $62(a4), d5 */
        r->d[5] = set_word(r->d[5], d5w);
        if (rd8(m, a4 + 0xD2u) == 0u) {                 /* 0x040974 tst.b $d2(a4) ; 0x040978 bne.b */
            a0 = 0x000C0E5Cu;                           /* 0x04097E lea.l $c0e5c.l, a0 */
        } else {
            a0 = 0x000C0F3Au;                           /* 0x04098C lea.l $c0f3a.l, a0 */
        }
    }

    /* 0x040A0C move.l $8(a4), d0 ; 0x040A10 move.l $c(a4), d1 ; 0x040A14 move.l $10(a4), d2 ;
       0x040A18 jsr $29bd8.l */
    r->a[0] = a0;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00040A1Eu);
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x040A1E move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x040A22 move.w d1, $26(a4) */

    if (rd32(m, a4 + 0x10u) <= 0x00007F00u) {           /* 0x040A26 cmpi.l #$7f00 ; 0x040A2E bhi.b */
        /* 0x040A30 move.b d4, d7 ; 0x040A32 movem.l d0-d1, -(a7) */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)r->d[4];
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        /* 0x040A36..0x040A46 */
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        push_long(m, r, 0x00040A4Cu);
        Gl_02B310(m, r);
        r->d[0] = rd32(m, r->a[7]);                     /* 0x040A4C movem.l (a7)+, d0-d1 */
        r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7]; /* 0x040A50 move.b d7, d4 */
    }

    r->d[2] = set_word(r->d[2], 0u);                    /* 0x040A52 move.w #$0, d2 */
    push_long(m, r, 0x00040A5Cu);                       /* 0x040A56 jsr $3058a.l */
    Gl_03058A(m, r);

    /* 0x040A5C move.l $3c(a4), d0 ; 0x040A60 andi.l #$ff00ff00, d0 ; 0x040A66 sne.b $d0(a4) */
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0xFF00FF00u;
    wr8(m, a4 + 0xD0u, (r->d[0] != 0u) ? 0xFFu : 0x00u);

    /* 0x040A6A move.w $24(a4), d0 ; 0x040A6E move.w $26(a4), d1 ; 0x040A72 addi.w #$100, d1 */
    d0w = rd16(m, a4 + 0x24u);
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0100u);
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w > 0x0200u) {                                /* 0x040A76 cmpi.w #$200 ; 0x040A7A bhi.w $40d6a */
        return a1_cull40D6A(m, r);                      /* 0x40D6A jsr $30880 ; clr.w (a4) ; rts */
    }
    d0w = (uint16_t)(d0w + 0x00D8u);                    /* 0x040A7E addi.w #$d8, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01B0u) {                                /* 0x040A82 cmpi.w #$1b0 ; 0x040A86 bhi.w $40d6a */
        return a1_cull40D6A(m, r);                      /* 0x40D6A jsr $30880 ; clr.w (a4) ; rts */
    }
    r->a[7] += 4u;                                      /* 0x040A8A rts */
    return 0;
}

/* ROM 0x40122: reload the angle (D6) and speed (D2) and re-aim the object, then run the tick. */
static int a1_40500_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[6] = 0u;                                       /* 0x040122 moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x040124 move.b $38(a4), d6 */
    r->d[2] = rd32(m, a4 + 0x64u);                      /* 0x040128 move.l $64(a4), d2 */
    push_long(m, r, 0x00040130u);                       /* 0x04012C jsr $40942(pc) */
    a1_aim40942(m, r);
    return a1_tick409BA(m, r);                          /* 0x040130 jmp $409ba(pc) */
}
/* ROM 0x40B5A: per-frame tick of the 0x40388/0x40404 states: hit points at +0x36 (0x30798 and
   0x25632), shot timer at +0x3a, anchor A0 from +0x8a/+0x76, project via 0x2DB44, draw via 0x30738
   and 0x2B310, then the +0x6c blink/cull test. */
static int a1_tick40B5A(const f3mem_t *m, f3regs_t *r)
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
        return a1_cull40D6A(m, r);                      /* 0x040BFC bhi.w $40d6a (cull) */
    }
    d0w = (uint16_t)((uint16_t)r->d[2] + 0x00D8u);      /* 0x040C00 addi.w #$d8, d2 */
    r->d[2] = set_word(r->d[2], d0w);
    if (d0w > 0x01B0u) {
        return a1_cull40D6A(m, r);                      /* 0x040C08 bhi.w $40d6a (cull) */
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
    return -1;                                          /* 0x40CCA blink path needs 0x3C830 */
}

/* ROM 0x404C0: easing tail of the 0x40388 handover (countdown expired): pull +0x1c toward -+0x64,
   integrate and run the 0x40B5A tick. */
static int a1_404C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0404C0 move.l $64(a4), d0 ; 0x0404C4 neg.l d0 ; 0x0404C6 sub.l $1c(a4), d0 ;
       0x0404CA asr.l #$7, d0 ; 0x0404CC move.l d0, d1 ; 0x0404CE asr.l #$1, d1 ;
       0x0404D0 add.l d1, d0 ; 0x0404D2 add.l d0, $1c(a4) */
    r->d[0] = (uint32_t)(-(int32_t)rd32(m, a4 + 0x64u));
    r->d[0] -= rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);
    r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1);
    r->d[0] = r->d[0] + r->d[1];
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
    /* 0x0404D6 move.l $18(a4), d0 ; 0x0404DA add.l d0, $8(a4) ;
       0x0404DE move.l $1c(a4), d1 ; 0x0404E2 add.l d1, $c(a4) ; 0x0404E6 jmp $40b5a(pc) */
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
    return a1_tick40B5A(m, r);
}

/* ROM 0x0308A4: set (0xFF) the byte at every 0x1C0-stride plane whose bit is set in D0.b (D2 planes). */
static void a1_scan308A4(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t d2w)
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
static int a1_release30880(const f3mem_t *m, f3regs_t *r)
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
        a1_scan308A4(m, r, r->a[1], 8u);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0), d0 */
    if ((uint8_t)r->d[0] != 0u) {                       /* 0x030896 beq.b $308a0 */
        r->a[1] = a5 + 0x544Au;                         /* 0x030898 lea.l $544a(a5), a1 */
        push_long(m, r, 0x000308A0u);                   /* 0x03089C jsr $308a4(pc) */
        a1_scan308A4(m, r, r->a[1], 8u);
    }
    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
    return 0;
}

/* ROM 0x40D6A: off-screen cull: release the object's plane masks and kill its counter. */
static int a1_cull40D6A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00040D70u);                       /* 0x040D6A jsr $30880.l */
    a1_release30880(m, r);
    wr16(m, r->a[4], 0u);                               /* 0x040D70 clr.w (a4) */
    r->a[7] += 4u;                                      /* 0x040D72 rts */
    return 0;
}

int Gl_040388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;

    /* 0x040388 subq.w #$1, $88(a4) ; 0x04038C bhi.b $403b0 */
    d0w = (uint16_t)(rd16(m, a4 + 0x88u) - 1u);
    wr16(m, a4 + 0x88u, d0w);
    if ((uint16_t)d0w != 0u && (d0w & 0x8000u) == 0u) {
        /* 0x0403B0 cmpi.w #$4, $76(a4) ; 0x0403B6 bpl.b $403c6 */
        if ((int16_t)rd16(m, a4 + 0x76u) < 4) {
            /* 0x0403B8 move.w $88(a4), d0 ; andi.w #$3 ; bne.b $403c6 */
            d0w = (uint16_t)(rd16(m, a4 + 0x88u) & 0x0003u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0u) {
                wr16(m, a4 + 0x76u, (uint16_t)(rd16(m, a4 + 0x76u) + 1u)); /* 0x0403C2 addq.w #$1 */
            }
        }
        /* 0x0403C6 move.l $b4(a4), d0 ; sub.l $1c(a4), d0 ; asr.l #$6 ; move.l d0, d1 ;
           asr.l #$1, d1 ; add.l d1, d0 ; add.l d0, $1c(a4) */
        r->d[0] = (uint32_t)((int32_t)(rd32(m, a4 + 0xB4u) - rd32(m, a4 + 0x1Cu)) >> 6);
        r->d[1] = (uint32_t)((int32_t)r->d[0] >> 1);
        r->d[0] = r->d[0] + r->d[1];
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);
        /* 0x0403DA move.l $b0(a4), d0 ; sub.l $18(a4), d0 ; asr.l #$5 ; add.l d0, $18(a4) */
        r->d[0] = (uint32_t)((int32_t)(rd32(m, a4 + 0xB0u) - rd32(m, a4 + 0x18u)) >> 5);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);
        /* 0x0403E8..0x0403F4 */
        r->d[0] = rd32(m, a4 + 0x18u);
        r->d[1] = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        return a1_tick40B5A(m, r);                      /* 0x0403F8 jmp $40b5a(pc) */
    }

    /* 0x04038E move.l #$40404, $4(a4) ; 0x040396 move.l #$100, $b4(a4) ;
       0x04039E move.l $80(a4), d0 ; 0x0403A2 move.l d0, $64(a4) ;
       0x0403A6 move.w #$20, $88(a4) */
    wr32(m, a4 + 4u, 0x00040404u);
    wr32(m, a4 + 0xB4u, 0x00000100u);
    r->d[0] = rd32(m, a4 + 0x80u);
    wr32(m, a4 + 0x64u, r->d[0]);
    wr16(m, a4 + 0x88u, 0x0020u);
    return a1_404C0(m, r);                              /* 0x0403AC jmp $404c0(pc) */
}
