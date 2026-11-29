/* ROM 0x0CD188: tick the two 16-byte state blocks at A5+0x1C68 and A5+0x1C78.
 * The word at A5+0x1C68 is the "initialized" test: when it is zero both blocks
 * are initialized through 0xCD1B0, then each block is run through the 0x0CD1CE
 * animation/state machine (a 4-entry jump table at ROM 0xCD1F6). */
#include "ea_auto.h"

static int cd404(const f3mem_t *m, f3regs_t *r);
static int cd42a(const f3mem_t *m, f3regs_t *r);
static int cd432(const f3mem_t *m, f3regs_t *r);
static int cd462(const f3mem_t *m, f3regs_t *r);
static int cd206(const f3mem_t *m, f3regs_t *r);
static int cd2a0(const f3mem_t *m, f3regs_t *r);
static int cd2e8(const f3mem_t *m, f3regs_t *r);
static int cd396(const f3mem_t *m, f3regs_t *r);
static int cd1ce(const f3mem_t *m, f3regs_t *r);

/* 0x0CD404: random horizontal velocity around +-12, stored at $c(A4). */
static int cd404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    push_long(m, r, 0x0CD40Au);
    Ea_001338(m, r);                               /* 0x0CD404 jsr $1338.l */
    w = (uint16_t)r->d[0];
    w = (uint16_t)((w >> 8) | (w << 8));           /* 0x0CD40A ror.w #8,d0 */
    d0 = (uint32_t)(int32_t)(int16_t)w;            /* 0x0CD40C ext.l d0 */
    d0 <<= 4;                                      /* 0x0CD40E lsl.l #4,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0CD410 swap d0 */
    r->d[0] = d0;
    w = (uint16_t)d0;
    if ((int16_t)w < 0)                            /* 0x0CD412 tst.w d0 ; bmi */
        w = (uint16_t)(w - 0x000Cu);               /* 0x0CD420 subi.w #$c,d0 */
    else
        w = (uint16_t)(w + 0x000Cu);               /* 0x0CD416 addi.w #$c,d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0Cu, w);                        /* 0x0CD41A/0x0CD424 move.w d0,$c(a4) */
    r->a[7] += 4u;                                 /* rts */
    return 0;
}

/* 0x0CD42A: clamp the vertical step to -50. */
static int cd42a(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x0Eu, 0xFFCEu);             /* 0x0CD42A move.w #$ffce,$e(a4) */
    r->a[7] += 4u;                                 /* 0x0CD430 rts */
    return 0;
}

/* 0x0CD432: advance the animation record when the tick counter runs out.
 * D0 = 0 while the current record still has ticks, -1 when it advanced. */
static int cd432(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t t;

    t = (uint16_t)(rd16(m, a4 + 2u) - 1u);         /* 0x0CD432 subq.w #1,$2(a4) */
    wr16(m, a4 + 2u, t);
    if ((int16_t)t > 0) {                          /* 0x0CD436 bgt $cd45e */
        r->d[0] = 0u;                              /* 0x0CD45E moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    a0 = rd32(m, a4 + 4u);                         /* 0x0CD438 movea.l $4(a4),a0 */
    a1 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0 + 6u); /* 0x0CD43C adda.w $6(a1),a1 */
    wr32(m, a4 + 4u, a1);                          /* 0x0CD442 move.l a1,$4(a4) */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 4u)); /* 0x0CD446 */
    wr16(m, a4 + 2u, (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 4u)); /* 0x0CD44C */
    if ((int16_t)rd16(m, a0 + 6u) <= 0)            /* 0x0CD450 tst.w $6(a0) ; bgt */
        wr8(m, a4, 1u);                            /* 0x0CD456 move.b #1,(a4) */
    r->d[0] = 0xFFFFFFFFu;                         /* 0x0CD45A moveq #-1,d0 */
    r->a[7] += 4u;
    return 0;
}

/* 0x0CD462: on-screen test and queue record push (2 zero words, 0xfc, y, x,
 * two zero words, then the long at the current record pointer). */
static int cd462(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, d1w, d2w;
    uint32_t p;

    d2w = ((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 1u : 0u; /* 0x0CD462 smi.b d2 ; andi.w #1 */
    r->d[2] = set_word(r->d[2], d2w);
    d0w = (uint16_t)((int16_t)rd16(m, a4 + 8u) >> 4);    /* 0x0CD46C move.w $8(a4),d0 ; asr.w #4 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)((int16_t)rd16(m, a4 + 0x0Au) >> 4); /* 0x0CD470 move.w $a(a4),d1 ; asr.w #4 */
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC4u));  /* 0x0CD478 sub.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w <= -0x10) goto out;           /* 0x0CD47C cmpi.w #$fff0 ; ble */
    if ((int16_t)d0w >= 0x140) goto out;           /* 0x0CD482 cmpi.w #$140 ; bge */
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1BC6u));  /* 0x0CD488 sub.w $1bc6(a5),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w <= -0x20) goto out;           /* 0x0CD48C cmpi.w #$ffe0 ; ble */
    if ((int16_t)d1w >= 0xE8) goto out;            /* 0x0CD492 cmpi.w #$e8 ; bge */
    if (rd16(m, a5 + 0x1CFEu) == 0) goto out;      /* 0x0CD498 tst.w $1cfe(a5) ; beq */
    p = rd32(m, a5 + 0x1D1Cu);                     /* 0x0CD49E movea.l $1d1c(a5),a0 */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD4A2 clr.w -(a0) */
    p -= 2u; wr16(m, p, d2w);                      /* 0x0CD4A4 move.w d2,-(a0) */
    p -= 2u; wr16(m, p, 0x00FCu);                  /* 0x0CD4A6 move.w #$fc,-(a0) */
    p -= 2u; wr16(m, p, d1w);                      /* 0x0CD4AA move.w d1,-(a0) */
    p -= 2u; wr16(m, p, d0w);                      /* 0x0CD4AC move.w d0,-(a0) */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD4AE clr.w -(a0) */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD4B0 clr.w -(a0) */
    p -= 4u; wr32(m, p, rd32(m, rd32(m, a4 + 4u))); /* 0x0CD4B2 move.l ([$4,a4]),-(a0) */
    r->a[0] = p;
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x0CD4B8 */
    wr32(m, a5 + 0x1D1Cu, p);                      /* 0x0CD4BC move.l a0,$1d1c(a5) */
out:
    r->a[7] += 4u;                                 /* 0x0CD4C0 rts */
    return 0;
}

/* 0x0CD206: state 0 - horizontal drift + ballistic vertical integration while
 * a record pointer is below 0xCD542, then the transition test. */
static int cd206(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w, e, n;

    wr8(m, a4 + 1u, 0u);                           /* 0x0CD206 clr.b $1(a4) */
    w = rd16(m, a4 + 0x0Cu);                       /* 0x0CD20A move.w $c(a4),d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + w)); /* 0x0CD20E add.w d0,$8(a4) */
    r->d[1] = set_word(r->d[1], w);                /* 0x0CD212 move.w d0,d1 */
    if ((int16_t)w < 0) {                          /* 0x0CD214 bmi $cd21e */
        n = (uint16_t)(-(int16_t)w);               /* 0x0CD21E neg.w d1 */
        n = (uint16_t)((int16_t)n >> 8);           /* 0x0CD220 asr.w #8,d1 */
        r->d[1] = set_word(r->d[1], n);
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) + n)); /* 0x0CD222 */
    } else {
        n = (uint16_t)((int16_t)w >> 8);           /* 0x0CD216 asr.w #8,d1 */
        r->d[1] = set_word(r->d[1], n);
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) - n)); /* 0x0CD218 */
    }
    push_long(m, r, 0x0CD22Au);                    /* 0x0CD226 bsr $cd432 */
    cd432(m, r);
    a0 = rd32(m, a4 + 4u);                         /* 0x0CD22A movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (r->d[0] != 0u) {                           /* 0x0CD22E beq (Z from $cd432) */
        if (rd8(m, a0 + 5u) != 0u)                 /* 0x0CD230 tst.b $5(a0) ; beq */
            wr16(m, a4 + 0x0Eu, 0xFFF5u);          /* 0x0CD236 move.w #$fff5,$e(a4) */
    }
    if ((int32_t)a0 < (int32_t)0x000CD542u) {      /* 0x0CD23C cmpa.l #$cd542 ; bge */
        e = rd16(m, a4 + 0x0Eu);                   /* 0x0CD244 move.w $e(a4),d0 */
        r->d[0] = set_word(r->d[0], e);
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + e)); /* 0x0CD248 */
        w = (uint16_t)((int16_t)e >> 4);           /* 0x0CD24C asr.w #4,d0 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - w)); /* 0x0CD24E */
        w = (uint16_t)((int16_t)w >> 2);           /* 0x0CD252 asr.w #2,d0 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - w)); /* 0x0CD254 */
    } else {
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 1u)); /* 0x0CD25A addq.w #1 */
    }
    if ((int8_t)rd8(m, a4) < 0)                    /* 0x0CD25E tst.b (a4) ; bmi */
        goto tail;
    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0x3D00)    /* 0x0CD262 cmpi.w #$3d00 ; bge */
        goto reset;
    push_long(m, r, 0x0CD270u);                    /* 0x0CD26A jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)r->d[0];                         /* 0x0CD270 ror.w #3,d0 */
    w = (uint16_t)((w >> 3) | (w << 13));
    w = (uint16_t)(w & 3u);                        /* 0x0CD272 andi.w #3,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                 /* 0x0CD276 beq $cd27e */
        push_long(m, r, 0x0CD27Cu);                /* 0x0CD278 bsr $cd404 */
        cd404(m, r);
        goto tail;                                 /* 0x0CD27C bra $cd29a */
    }
reset:
    wr16(m, a4 + 0x0Eu, 0u);                       /* 0x0CD27E clr.w $e(a4) */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x10u)); /* 0x0CD282 */
    wr8(m, a4 + 1u, 1u);                           /* 0x0CD288 move.b #1,$1(a4) */
    wr16(m, a4 + 2u, 0u);                          /* 0x0CD28E clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x000CD5A2u);                 /* 0x0CD292 move.l #$cd5a2,$4(a4) */
tail:
    push_long(m, r, 0x0CD29Eu);                    /* 0x0CD29A bsr $cd462 */
    cd462(m, r);
    r->a[7] += 4u;                                 /* 0x0CD29E rts */
    return 0;
}

/* 0x0CD2A0: state 1 - small vertical ramp with a +-8 horizontal kick; when the
 * ramp passes A5+0x1C9E the state falls through into state 2. */
static int cd2a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w, e;

    wr8(m, a4 + 1u, 1u);                           /* 0x0CD2A0 move.b #1,$1(a4) */
    e = rd16(m, a4 + 0x0Eu);                       /* 0x0CD2A6 move.w $e(a4),d0 */
    r->d[0] = set_word(r->d[0], e);
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + e)); /* 0x0CD2AA */
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) + 2u)); /* 0x0CD2AE */
    w = ((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 0xFFFFu : 0x0000u; /* 0x0CD2B2 smi.b d0 */
    w = (uint16_t)(w + w);                         /* 0x0CD2BA add.w d0,d0 */
    w = (uint16_t)(w + 1u);                        /* 0x0CD2BC addq.w #1,d0 */
    w = (uint16_t)(w << 3);                        /* 0x0CD2BE lsl.w #3,d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + w)); /* 0x0CD2C0 */
    w = (uint16_t)((int16_t)rd16(m, a4 + 0x0Au) >> 4);  /* 0x0CD2C4 asr.w #4,d0 */
    r->d[0] = set_word(r->d[0], w);
    if ((int16_t)w > (int16_t)rd16(m, a5 + 0x1C9Eu)) {  /* 0x0CD2CA cmp.w ; ble */
        wr16(m, a4 + 2u, 0u);                      /* 0x0CD2D0 clr.w $2(a4) */
        wr32(m, a4 + 4u, 0x000CD5EAu);             /* 0x0CD2D4 move.l #$cd5ea,$4(a4) */
        return cd2e8(m, r);                        /* 0x0CD2DC bra $cd2e8 */
    }
    push_long(m, r, 0x0CD2E2u);                    /* 0x0CD2DE bsr $cd432 */
    cd432(m, r);
    push_long(m, r, 0x0CD2E6u);                    /* 0x0CD2E2 bsr $cd462 */
    cd462(m, r);
    r->a[7] += 4u;                                 /* 0x0CD2E6 rts */
    return 0;
}

/* 0x0CD2E8: state 2 - while the record is live, push a queued effect; once it
 * ends, seed velocity, y and gravity from the scroll registers and go to 3. */
static int cd2e8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, p;
    uint16_t w, d0w, d1w;

    wr8(m, a4 + 1u, 2u);                           /* 0x0CD2E8 move.b #2,$1(a4) */
    push_long(m, r, 0x0CD2F2u);                    /* 0x0CD2EE bsr $cd432 */
    cd432(m, r);
    if ((int8_t)rd8(m, a4) < 0)                    /* 0x0CD2F2 tst.b (a4) ; bmi */
        goto check;
    push_long(m, r, 0x0CD2FAu);                    /* 0x0CD2F6 bsr $cd42a */
    cd42a(m, r);
    push_long(m, r, 0x0CD300u);                    /* 0x0CD2FA jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)r->d[0];                         /* 0x0CD300 ror.w #8,d0 */
    w = (uint16_t)((w >> 8) | (w << 8));
    d0 = (uint32_t)(int32_t)(int16_t)w;            /* 0x0CD302 ext.l d0 */
    d0 <<= 7;                                      /* 0x0CD304 lsl.l #7,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x0CD306 swap d0 */
    r->d[0] = d0;
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + (uint16_t)d0)); /* 0x0CD308 */
    push_long(m, r, 0x0CD312u);                    /* 0x0CD30C jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)r->d[0];                         /* 0x0CD312 ror.w #8,d0 */
    w = (uint16_t)((w >> 8) | (w << 8));
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0Cu, w);                        /* 0x0CD314 */
    w = (uint16_t)(rd16(m, a5 + 0x1C9Eu) << 4);    /* 0x0CD318 move.w $1c9e(a5),d0 ; lsl.w #4 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0Au, w);                        /* 0x0CD31E */
    wr16(m, a4 + 2u, 0u);                          /* 0x0CD322 clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x000CD62Au);                 /* 0x0CD326 move.l #$cd62a,$4(a4) */
    wr8(m, a4 + 1u, 3u);                           /* 0x0CD32E move.b #3,$1(a4) */
    r->a[7] += 4u;                                 /* 0x0CD334 rts */
    return 0;
check:
    if ((int32_t)rd32(m, rd32(m, a4 + 4u)) <= 0)   /* 0x0CD336 tst.l ([$4,a4]) ; ble */
        goto out;
    d0w = (uint16_t)((int16_t)rd16(m, a4 + 8u) >> 4); /* 0x0CD33E move.w $8(a4),d0 ; asr.w #4 */
    r->d[0] = set_word(r->d[0], d0w);
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC4u)); /* 0x0CD344 sub.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w <= -0x10) goto out;           /* 0x0CD348 cmpi.w #$fff0 ; ble */
    if ((int16_t)d0w >= 0x140) goto out;           /* 0x0CD34E cmpi.w #$140 ; bge */
    d1w = (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x10u); /* 0x0CD354 move.w ; subi.w #$10 */
    r->d[1] = set_word(r->d[1], d1w);
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x1BC6u)); /* 0x0CD35C sub.w $1bc6(a5),d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w <= -0x20) goto out;           /* 0x0CD360 cmpi.w #$ffe0 ; ble */
    if ((int16_t)d1w >= 0xE8) goto out;            /* 0x0CD366 cmpi.w #$e8 ; bge */
    if (rd16(m, a5 + 0x1CFEu) == 0) goto out;      /* 0x0CD36C tst.w $1cfe(a5) ; beq */
    p = rd32(m, a5 + 0x1D1Cu);                     /* 0x0CD372 movea.l $1d1c(a5),a0 */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD376 clr.w -(a0) */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD378 clr.w -(a0) */
    p -= 2u; wr16(m, p, 0x00FCu);                  /* 0x0CD37A move.w #$fc,-(a0) */
    p -= 2u; wr16(m, p, d1w);                      /* 0x0CD37E move.w d1,-(a0) */
    p -= 2u; wr16(m, p, d0w);                      /* 0x0CD380 move.w d0,-(a0) */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD382 clr.w -(a0) */
    p -= 2u; wr16(m, p, 0u);                       /* 0x0CD384 clr.w -(a0) */
    p -= 4u; wr32(m, p, rd32(m, rd32(m, a4 + 4u))); /* 0x0CD386 move.l ([$4,a4]),-(a0) */
    r->a[0] = p;
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x0CD38C */
    wr32(m, a5 + 0x1D1Cu, p);                      /* 0x0CD390 move.l a0,$1d1c(a5) */
out:
    r->a[7] += 4u;                                 /* 0x0CD394 rts */
    return 0;
}

/* 0x0CD396: state 3 - +-14 horizontal sway and vertical deceleration; at the
 * bottom of the arc hand back to state 0 with velocity from 0x0CD404. */
static int cd396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, e, s;

    wr8(m, a4 + 1u, 3u);                           /* 0x0CD396 move.b #3,$1(a4) */
    w = ((int16_t)rd16(m, a4 + 0x0Cu) < 0) ? 0xFFFFu : 0x0000u; /* 0x0CD39C smi.b d0 */
    w = (uint16_t)(w + w);                         /* 0x0CD3A4 add.w d0,d0 */
    w = (uint16_t)(w + 1u);                        /* 0x0CD3A6 addq.w #1,d0 */
    r->d[1] = set_word(r->d[1], w);                /* 0x0CD3A8 move.w d0,d1 */
    w = (uint16_t)(w << 4);                        /* 0x0CD3AA lsl.w #4,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x0CD3AC add.w d1,d1 */
    w = (uint16_t)(w - (uint16_t)r->d[1]);         /* 0x0CD3AE sub.w d1,d0 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + w)); /* 0x0CD3B0 add.w d0,$8(a4) */
    e = rd16(m, a4 + 0x0Eu);                       /* 0x0CD3B4 move.w $e(a4),d0 */
    r->d[0] = set_word(r->d[0], e);
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + e)); /* 0x0CD3B8 */
    s = (uint16_t)((int16_t)e >> 4);               /* 0x0CD3BC asr.w #4,d0 */
    r->d[0] = set_word(r->d[0], s);
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - s)); /* 0x0CD3BE */
    s = (uint16_t)((int16_t)s >> 1);               /* 0x0CD3C2 asr.w #1,d0 */
    r->d[0] = set_word(r->d[0], s);
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - s)); /* 0x0CD3C4 */
    push_long(m, r, 0x0CD3CCu);                    /* 0x0CD3C8 bsr $cd432 */
    cd432(m, r);
    if ((int8_t)rd8(m, a4) < 0)                    /* 0x0CD3CC tst.b (a4) ; bmi */
        goto tail;
    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0x3B00)    /* 0x0CD3D0 cmpi.w #$3b00 ; bge */
        goto vel;
    push_long(m, r, 0x0CD3DEu);                    /* 0x0CD3D8 jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)((uint16_t)r->d[0] & 3u);        /* 0x0CD3DE andi.w #3,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u)                                   /* 0x0CD3E2 bne $cd3fa */
        goto vel;
    wr16(m, a4 + 2u, 0u);                          /* 0x0CD3E4 clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x000CD4C2u);                 /* 0x0CD3E8 move.l #$cd4c2,$4(a4) */
    push_long(m, r, 0x0CD3F4u);                    /* 0x0CD3F0 bsr $cd404 */
    cd404(m, r);
    wr8(m, a4 + 1u, 0u);                           /* 0x0CD3F4 sf.b $1(a4) */
    goto tail;                                     /* 0x0CD3F8 bra $cd3fe */
vel:
    push_long(m, r, 0x0CD3FEu);                    /* 0x0CD3FA bsr $cd42a */
    cd42a(m, r);
tail:
    push_long(m, r, 0x0CD402u);                    /* 0x0CD3FE bsr $cd462 */
    cd462(m, r);
    r->a[7] += 4u;                                 /* 0x0CD402 rts */
    return 0;
}

/* 0x0CD1CE: wrap $8(A4) into the -0x2a00..0x15ff window, then dispatch on the
 * state byte at $1(A4) through the jump table at ROM 0xCD1F6. */
static int cd1ce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    int rc;

    wr8(m, a4, 0xFFu);                             /* 0x0CD1CE st.b (a4) */
    d0 = rd16(m, a4 + 8u);                         /* 0x0CD1D0 move.w $8(a4),d0 */
    d0 = (uint16_t)(d0 + 0x2A00u);                 /* 0x0CD1D4 addi.w #$2a00,d0 */
    d0 = (uint16_t)(d0 & 0x3FFFu);                 /* 0x0CD1D8 andi.w #$3fff,d0 */
    d0 = (uint16_t)(d0 - 0x2A00u);                 /* 0x0CD1DC subi.w #$2a00,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    wr16(m, a4 + 8u, (uint16_t)d0);                /* 0x0CD1E0 move.w d0,$8(a4) */
    d0 = rd8(m, a4 + 1u);                          /* 0x0CD1E4 moveq #$0,d0 ; move.b $1(a4),d0 */
    r->d[0] = d0;
    r->a[0] = rd32(m, 0x000CD1F6u + d0 * 4u);      /* 0x0CD1EA movea.l $cd1f6(pc,d0.w),a0 */
    push_long(m, r, 0x0CD1F4u);                    /* 0x0CD1F2 jsr (a0) */
    switch (d0) {
    case 0: rc = cd206(m, r); break;
    case 1: rc = cd2a0(m, r); break;
    case 2: rc = cd2e8(m, r); break;
    case 3: rc = cd396(m, r); break;
    default: r->a[7] += 4u; rc = -1; break;
    }
    if (rc < 0)
        return rc;
    r->a[7] += 4u;                                 /* 0x0CD1F4 rts */
    return 0;
}

int Ea_0CD188(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int rc;

    if (rd16(m, a5 + 0x1C68u) == 0) {              /* 0x0CD188 tst.w $1c68(a5) ; bne */
        r->a[4] = a5 + 0x1C68u;                    /* 0x0CD18E lea.l $1c68(a5),a4 */
        push_long(m, r, 0x0CD196u);                /* 0x0CD192 bsr $cd1b0 */
        rc = Ea_0CD1B0(m, r);
        if (rc < 0) return rc;
        r->a[4] = a5 + 0x1C78u;                    /* 0x0CD196 lea.l $1c78(a5),a4 */
        push_long(m, r, 0x0CD19Eu);                /* 0x0CD19A bsr $cd1b0 */
        rc = Ea_0CD1B0(m, r);
        if (rc < 0) return rc;
    }
    r->a[4] = a5 + 0x1C68u;                        /* 0x0CD19E lea.l $1c68(a5),a4 */
    push_long(m, r, 0x0CD1A6u);                    /* 0x0CD1A2 bsr $cd1ce */
    rc = cd1ce(m, r);
    if (rc < 0) return rc;
    r->a[4] = a5 + 0x1C78u;                        /* 0x0CD1A6 lea.l $1c78(a5),a4 */
    push_long(m, r, 0x0CD1AEu);                    /* 0x0CD1AA bsr $cd1ce */
    rc = cd1ce(m, r);
    if (rc < 0) return rc;
    r->a[7] = sp + 4u;                             /* 0x0CD1AE rts */
    return 0;
}
