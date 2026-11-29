/* ROM 0x0CD1CE: per-frame tick of an elevator-related object at A4 (0x0CD188
 * calls it with A4 = each of the two objects in turn).  It wraps the object's
 * word x position at $8(A4) into the -0x2A00..0x15FF window, marks it alive,
 * and dispatches on the state byte $1(A4) through the 4-entry ROM table at
 * 0x0CD1F6 (0x0CD206 / 0x0CD2A0 / 0x0CD2E8 / 0x0CD396).
 *
 * A4 layout: +0 alive flag (byte), +1 state (byte), +2 op delay (word),
 * +4 script pointer (long), +8 x, +A y, +C vx, +E vy (words).
 *
 * Helpers: 0x0CD432 runs one script op, 0x0CD42A resets vy, 0x0CD404 picks a
 * random vx, 0x0CD462 pushes an 18-byte sprite record onto the queue at
 * A5+0x1D1C when the object is on screen.  0x0CD2E8 and 0x0CD396 carry their
 * own copies of those blocks. */
#include "ea_auto.h"

static void ea_cd404(const f3mem_t *m, f3regs_t *r);
static void ea_cd42a(const f3mem_t *m, f3regs_t *r);
static void ea_cd432(const f3mem_t *m, f3regs_t *r);
static void ea_cd462(const f3mem_t *m, f3regs_t *r);
static void ea_cd206(const f3mem_t *m, f3regs_t *r);
static void ea_cd2a0(const f3mem_t *m, f3regs_t *r);
static void ea_cd2e8(const f3mem_t *m, f3regs_t *r);
static void ea_cd396(const f3mem_t *m, f3regs_t *r);

/* 0x0CD404: vx = +-(ror(seed) + 0xC). */
static void ea_cd404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x0CD40Au);                        /* 0x0CD404 jsr $1338.l */
    Ea_001338(m, r);

    w = (uint16_t)r->d[0];                             /* 0x0CD40A ror.w #8,d0 */
    w = (uint16_t)((w >> 8) | (w << 8));
    r->d[0] = (uint32_t)(int32_t)(int16_t)w;           /* 0x0CD40C ext.l d0 */
    r->d[0] <<= 4;                                     /* 0x0CD40E lsl.l #4,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x0CD410 swap d0 */
    if ((int16_t)r->d[0] < 0) {                        /* 0x0CD412 tst.w d0 ; bmi */
        w = (uint16_t)((uint16_t)r->d[0] - 0x000Cu);   /* 0x0CD420 subi.w #$c,d0 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x0Cu, w);                        /* 0x0CD424 move.w d0,$c(a4) */
    } else {
        w = (uint16_t)((uint16_t)r->d[0] + 0x000Cu);   /* 0x0CD416 addi.w #$c,d0 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x0Cu, w);                        /* 0x0CD41A move.w d0,$c(a4) */
    }
    r->a[7] += 4u;                                     /* 0x0CD41E/0x0CD428 rts */
}

/* 0x0CD42A: vy = -0x32. */
static void ea_cd42a(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x0Eu, 0xFFCEu);                 /* 0x0CD42A move.w #$ffce,$e(a4) */
    r->a[7] += 4u;                                     /* 0x0CD430 rts */
}

/* 0x0CD432: run one op of the script at $4(A4).  D0 = -1 when an op boundary
 * was crossed, 0 while the delay at $2(A4) still runs. */
static void ea_cd432(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t d;

    d = (uint16_t)(rd16(m, a4 + 2u) - 1u);             /* 0x0CD432 subq.w #1,$2(a4) */
    wr16(m, a4 + 2u, d);
    if ((int16_t)d > 0) {                              /* 0x0CD436 bgt $cd45e */
        r->d[0] = 0u;                                  /* 0x0CD45E moveq #0,d0 */
        r->a[7] += 4u;                                 /* 0x0CD45C rts */
        return;
    }
    a0 = rd32(m, a4 + 4u);                             /* 0x0CD438 movea.l $4(a4),a0 */
    a1 = a0;                                           /* 0x0CD43C movea.l a0,a1 */
    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + 6u);/* 0x0CD43E adda.w $6(a1),a1 */
    r->a[0] = a0;
    r->a[1] = a1;
    wr32(m, a4 + 4u, a1);                              /* 0x0CD442 move.l a1,$4(a4) */
    d = (uint16_t)(int16_t)(int8_t)rd8(m, a1 + 4u);    /* 0x0CD446 move.b $4(a1),d0 ; ext.w */
    r->d[0] = set_word(r->d[0], d);
    wr16(m, a4 + 2u, d);                               /* 0x0CD44C move.w d0,$2(a4) */
    if ((int16_t)rd16(m, a0 + 6u) <= 0)                /* 0x0CD450 tst.w $6(a0) ; bgt */
        wr8(m, a4, 1u);                                /* 0x0CD456 move.b #1,(a4) */
    r->d[0] = 0xFFFFFFFFu;                             /* 0x0CD45A moveq #-1,d0 */
    r->a[7] += 4u;                                     /* 0x0CD45C rts */
}

/* 0x0CD462: push the 18-byte shadow sprite of A4 onto A5+0x1D1C. */
static void ea_cd462(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0;
    uint16_t d0, d1;

    /* 0x0CD462 tst.w $c(a4) ; smi.b d2 ; andi.w #1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)rd16(m, a4 + 0x0Cu) < 0));

    d0 = (uint16_t)((int16_t)rd16(m, a4 + 8u) >> 4);   /* 0x0CD46C move.w $8(a4),d0 ; asr.w #4 */
    d1 = (uint16_t)((int16_t)rd16(m, a4 + 0x0Au) >> 4);/* 0x0CD470 move.w $a(a4),d1 ; asr.w #4 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));       /* 0x0CD478 sub.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= (int16_t)0xFFF0)                /* 0x0CD47C cmpi.w #$fff0 ; ble */
        goto out;
    if ((int16_t)d0 >= 0x140)                          /* 0x0CD482 cmpi.w #$140 ; bge */
        goto out;
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));       /* 0x0CD488 sub.w $1bc6(a5),d1 */
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d1 <= (int16_t)0xFFF0)                /* 0x0CD48C */
        goto out;
    if ((int16_t)d1 >= 0xE8)                           /* 0x0CD492 */
        goto out;
    if (rd16(m, a5 + 0x1CFEu) == 0u)                   /* 0x0CD498 tst.w $1cfe(a5) */
        goto out;

    a0 = rd32(m, a5 + 0x1D1Cu);                        /* 0x0CD49E movea.l $1d1c(a5),a0 */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD4A2 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[2]);                    /* 0x0CD4A4 move.w d2,-(a0) */
    a0 -= 2u;
    wr16(m, a0, 0x00FCu);                              /* 0x0CD4A6 move.w #$fc,-(a0) */
    a0 -= 2u;
    wr16(m, a0, d1);                                   /* 0x0CD4AA move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0, d0);                                   /* 0x0CD4AC move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD4AE clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD4B0 clr.w -(a0) */
    a0 -= 4u;
    wr32(m, a0, rd32(m, rd32(m, a4 + 4u)));            /* 0x0CD4B2 move.l ([$4,a4]),-(a0) */
    wr16(m, a5 + 0x1CFEu,                              /* 0x0CD4B8 subq.w #1,$1cfe(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    r->a[0] = a0;
    wr32(m, a5 + 0x1D1Cu, a0);                         /* 0x0CD4BC move.l a0,$1d1c(a5) */
out:
    r->a[7] += 4u;                                     /* 0x0CD4C0 rts */
}

/* 0x0CD206: state 0 - slide along x while vx decays, then pick the next state
 * from the y position. */
static void ea_cd206(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t v;

    wr8(m, a4 + 1u, 0u);                               /* 0x0CD206 clr.b $1(a4) */
    v = rd16(m, a4 + 0x0Cu);                           /* 0x0CD20A move.w $c(a4),d0 */
    r->d[0] = set_word(r->d[0], v);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + v));/* 0x0CD20E add.w d0,$8(a4) */
    r->d[1] = set_word(r->d[1], v);                    /* 0x0CD212 move.w d0,d1 */
    if ((int16_t)v < 0) {                              /* 0x0CD214 bmi $cd21e */
        uint16_t t = (uint16_t)(0u - v);               /* 0x0CD21E neg.w d1 */
        r->d[1] = set_word(r->d[1], t);
        t = (uint16_t)((int16_t)t >> 8);               /* 0x0CD220 asr.w #8,d1 */
        r->d[1] = set_word(r->d[1], t);
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) + t)); /* 0x0CD222 add.w d1,$c(a4) */
    } else {
        uint16_t t = (uint16_t)((int16_t)v >> 8);      /* 0x0CD216 asr.w #8,d1 */
        r->d[1] = set_word(r->d[1], t);
        wr16(m, a4 + 0x0Cu, (uint16_t)(rd16(m, a4 + 0x0Cu) - t)); /* 0x0CD218 sub.w d1,$c(a4) */
    }

    push_long(m, r, 0x0CD22Au);                        /* 0x0CD226 bsr $cd432 */
    ea_cd432(m, r);

    a0 = rd32(m, a4 + 4u);                             /* 0x0CD22A movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (a0 != 0u && rd8(m, a0 + 5u) != 0u)             /* 0x0CD22E beq / 0x0CD230 tst.b / 0x0CD234 beq */
        wr16(m, a4 + 0x0Eu, 0xFFF5u);                  /* 0x0CD236 move.w #$fff5,$e(a4) */

    if (a0 >= 0x0CD542u) {                             /* 0x0CD23C cmpa.l #$cd542,a0 ; bge */
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + 1u)); /* 0x0CD25A addq.w #1,$a(a4) */
    } else {
        v = rd16(m, a4 + 0x0Eu);                       /* 0x0CD244 move.w $e(a4),d0 */
        r->d[0] = set_word(r->d[0], v);
        wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + v));  /* 0x0CD248 add.w d0,$a(a4) */
        v = (uint16_t)((int16_t)v >> 4);               /* 0x0CD24C asr.w #4,d0 */
        r->d[0] = set_word(r->d[0], v);
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - v));  /* 0x0CD24E sub.w d0,$e(a4) */
        v = (uint16_t)((int16_t)v >> 2);               /* 0x0CD252 asr.w #2,d0 */
        r->d[0] = set_word(r->d[0], v);
        wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - v));  /* 0x0CD254 sub.w d0,$e(a4) */
    }

    if ((int8_t)rd8(m, a4) < 0)                        /* 0x0CD25E tst.b (a4) ; bmi */
        goto emit;
    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0x3D00)        /* 0x0CD262 cmpi.w #$3d00 ; bge */
        goto advance;

    push_long(m, r, 0x0CD270u);                        /* 0x0CD26A jsr $1338.l */
    Ea_001338(m, r);
    v = (uint16_t)r->d[0];                             /* 0x0CD270 ror.w #3,d0 */
    v = (uint16_t)((v >> 3) | (v << 13));
    r->d[0] = set_word(r->d[0], v);
    v = (uint16_t)(v & 0x0003u);                       /* 0x0CD272 andi.w #3,d0 */
    r->d[0] = set_word(r->d[0], v);
    if (v == 0u)                                       /* 0x0CD276 beq */
        goto advance;
    push_long(m, r, 0x0CD27Cu);                        /* 0x0CD278 bsr $cd404 */
    ea_cd404(m, r);
    goto emit;                                         /* 0x0CD27C bra */

advance:                                               /* 0x0CD27E */
    wr16(m, a4 + 0x0Eu, 0u);                           /* clr.w $e(a4) */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) - 0x10u)); /* subi.w #$10,$a(a4) */
    wr8(m, a4 + 1u, 1u);                               /* move.b #1,$1(a4) */
    wr16(m, a4 + 2u, 0u);                              /* clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x0CD5A2u);                       /* move.l #$cd5a2,$4(a4) */

emit:                                                  /* 0x0CD29A */
    push_long(m, r, 0x0CD29Eu);                        /* 0x0CD29A bsr $cd462 */
    ea_cd462(m, r);
    r->a[7] += 4u;                                     /* 0x0CD29E rts */
}

/* 0x0CD2A0: state 1 - the elevator car rises; at the top it falls through
 * into state 2 (a bra, not a call). */
static void ea_cd2a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    wr8(m, a4 + 1u, 1u);                               /* 0x0CD2A0 move.b #1,$1(a4) */
    v = rd16(m, a4 + 0x0Eu);                           /* 0x0CD2A6 move.w $e(a4),d0 */
    r->d[0] = set_word(r->d[0], v);
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + v)); /* 0x0CD2AA add.w d0,$a(a4) */
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) + 2u));/* 0x0CD2AE addq.w #2,$e(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) |                /* 0x0CD2B2 tst.w $c(a4) ; 0x0CD2B6 smi.b d0 */
              ((int16_t)rd16(m, a4 + 0x0Cu) < 0 ? 0x000000FFu : 0x00000000u);
    r->d[0] = set_word(r->d[0],                         /* 0x0CD2B8 ext.w d0 */
                       (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]);

    v = (uint16_t)r->d[0];
    v = (uint16_t)(v + v);                             /* 0x0CD2BA add.w d0,d0 */
    v = (uint16_t)(v + 1u);                            /* 0x0CD2BC addq.w #1,d0 */
    v = (uint16_t)(v << 3);                            /* 0x0CD2BE lsl.w #3,d0 */
    r->d[0] = set_word(r->d[0], v);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + v));/* 0x0CD2C0 add.w d0,$8(a4) */

    v = rd16(m, a4 + 0x0Au);                           /* 0x0CD2C4 move.w $a(a4),d0 */
    r->d[0] = set_word(r->d[0], v);
    v = (uint16_t)((int16_t)v >> 4);                   /* 0x0CD2C8 asr.w #4,d0 */
    r->d[0] = set_word(r->d[0], v);
    if ((int16_t)v <= (int16_t)rd16(m, r->a[5] + 0x1C9Eu)) { /* 0x0CD2CA cmp.w $1c9e(a5),d0 ; ble */
        push_long(m, r, 0x0CD2E2u);                    /* 0x0CD2DE bsr $cd432 */
        ea_cd432(m, r);
        push_long(m, r, 0x0CD2E6u);                    /* 0x0CD2E2 bsr $cd462 */
        ea_cd462(m, r);
        r->a[7] += 4u;                                 /* 0x0CD2E6 rts */
        return;
    }
    wr16(m, a4 + 2u, 0u);                              /* 0x0CD2D0 clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x0CD5EAu);                       /* 0x0CD2D4 move.l #$cd5ea,$4(a4) */
    ea_cd2e8(m, r);                                    /* 0x0CD2DC bra $cd2e8 (tail) */
}

/* 0x0CD2E8: state 2 - drop, then hand over to state 3 at the car line. */
static void ea_cd2e8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0;
    uint16_t w, d0, d1;

    wr8(m, a4 + 1u, 2u);                               /* 0x0CD2E8 move.b #2,$1(a4) */
    push_long(m, r, 0x0CD2F2u);                        /* 0x0CD2EE bsr $cd432 */
    ea_cd432(m, r);
    if ((int8_t)rd8(m, a4) < 0)                        /* 0x0CD2F2 tst.b (a4) ; bmi */
        goto offscreen;

    push_long(m, r, 0x0CD2FAu);                        /* 0x0CD2F6 bsr $cd42a */
    ea_cd42a(m, r);

    push_long(m, r, 0x0CD300u);                        /* 0x0CD2FA jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)r->d[0];                             /* 0x0CD300 ror.w #8,d0 */
    w = (uint16_t)((w >> 8) | (w << 8));
    r->d[0] = (uint32_t)(int32_t)(int16_t)w;           /* 0x0CD302 ext.l d0 */
    r->d[0] <<= 7;                                     /* 0x0CD304 lsl.l #7,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x0CD306 swap d0 */
    wr16(m, a4 + 8u,                                   /* 0x0CD308 add.w d0,$8(a4) */
         (uint16_t)(rd16(m, a4 + 8u) + (uint16_t)r->d[0]));

    push_long(m, r, 0x0CD312u);                        /* 0x0CD30C jsr $1338.l */
    Ea_001338(m, r);
    w = (uint16_t)r->d[0];                             /* 0x0CD312 ror.w #8,d0 */
    w = (uint16_t)((w >> 8) | (w << 8));
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0Cu, w);                            /* 0x0CD314 move.w d0,$c(a4) */
    w = (uint16_t)(rd16(m, a5 + 0x1C9Eu) << 4);        /* 0x0CD318 move.w $1c9e(a5),d0 ; lsl.w #4 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0Au, w);                            /* 0x0CD31E move.w d0,$a(a4) */
    wr16(m, a4 + 2u, 0u);                              /* 0x0CD322 clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x0CD62Au);                       /* 0x0CD326 move.l #$cd62a,$4(a4) */
    wr8(m, a4 + 1u, 3u);                               /* 0x0CD32E move.b #3,$1(a4) */
    r->a[7] += 4u;                                     /* 0x0CD334 rts */
    return;

offscreen:                                             /* 0x0CD336 */
    if ((int32_t)rd32(m, rd32(m, a4 + 4u)) <= 0)       /* tst.l ([$4,a4]) ; ble */
        goto done;
    d0 = (uint16_t)((int16_t)rd16(m, a4 + 8u) >> 4);   /* 0x0CD33E move.w $8(a4),d0 ; asr.w #4 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));       /* 0x0CD344 sub.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 <= (int16_t)0xFFF0)                /* 0x0CD348 cmpi.w #$fff0 ; ble */
        goto done;
    if ((int16_t)d0 >= 0x140)                          /* 0x0CD34E cmpi.w #$140 ; bge */
        goto done;
    d1 = (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x10u);    /* 0x0CD354 move.w $1c9e(a5),d1 ; subi.w #$10 */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));       /* 0x0CD35C sub.w $1bc6(a5),d1 */
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)d1 <= (int16_t)0xFFE0)                /* 0x0CD360 cmpi.w #$ffe0 ; ble */
        goto done;
    if ((int16_t)d1 >= 0xE8)                           /* 0x0CD366 cmpi.w #$e8 ; bge */
        goto done;
    if (rd16(m, a5 + 0x1CFEu) == 0u)                   /* 0x0CD36C tst.w $1cfe(a5) */
        goto done;

    a0 = rd32(m, a5 + 0x1D1Cu);                        /* 0x0CD372 movea.l $1d1c(a5),a0 */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD376 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD378 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, 0x00FCu);                              /* 0x0CD37A move.w #$fc,-(a0) */
    a0 -= 2u;
    wr16(m, a0, d1);                                   /* 0x0CD37E move.w d1,-(a0) */
    a0 -= 2u;
    wr16(m, a0, d0);                                   /* 0x0CD380 move.w d0,-(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD382 clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);                                   /* 0x0CD384 clr.w -(a0) */
    a0 -= 4u;
    wr32(m, a0, rd32(m, rd32(m, a4 + 4u)));            /* 0x0CD386 move.l ([$4,a4]),-(a0) */
    wr16(m, a5 + 0x1CFEu,                              /* 0x0CD38C subq.w #1,$1cfe(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    r->a[0] = a0;
    wr32(m, a5 + 0x1D1Cu, a0);                         /* 0x0CD390 move.l a0,$1d1c(a5) */
done:
    r->a[7] += 4u;                                     /* 0x0CD394 rts */
}

/* 0x0CD396: state 3 - release the car and bounce back to state 0. */
static void ea_cd396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0, d1;

    wr8(m, a4 + 1u, 3u);                               /* 0x0CD396 move.b #3,$1(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |                /* 0x0CD39C tst.w $c(a4) ; 0x0CD3A0 smi.b d0 */
              ((int16_t)rd16(m, a4 + 0x0Cu) < 0 ? 0x000000FFu : 0x00000000u);
    r->d[0] = set_word(r->d[0],                         /* 0x0CD3A2 ext.w d0 */
                       (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]);

    d0 = (uint16_t)r->d[0];
    d0 = (uint16_t)(d0 + d0);                          /* 0x0CD3A4 add.w d0,d0 */
    d0 = (uint16_t)(d0 + 1u);                          /* 0x0CD3A6 addq.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = d0;                                           /* 0x0CD3A8 move.w d0,d1 */
    r->d[1] = set_word(r->d[1], d1);
    d0 = (uint16_t)(d0 << 4);                          /* 0x0CD3AA lsl.w #4,d0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(d1 + d1);                          /* 0x0CD3AC add.w d1,d1 */
    r->d[1] = set_word(r->d[1], d1);
    d0 = (uint16_t)(d0 - d1);                          /* 0x0CD3AE sub.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 8u, (uint16_t)(rd16(m, a4 + 8u) + d0));/* 0x0CD3B0 add.w d0,$8(a4) */

    d0 = rd16(m, a4 + 0x0Eu);                          /* 0x0CD3B4 move.w $e(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a4 + 0x0Au) + d0)); /* 0x0CD3B8 add.w d0,$a(a4) */
    d0 = (uint16_t)((int16_t)d0 >> 4);                 /* 0x0CD3BC asr.w #4,d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - d0)); /* 0x0CD3BE sub.w d0,$e(a4) */
    d0 = (uint16_t)((int16_t)d0 >> 1);                 /* 0x0CD3C2 asr.w #1,d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0x0Eu, (uint16_t)(rd16(m, a4 + 0x0Eu) - d0)); /* 0x0CD3C4 sub.w d0,$e(a4) */

    push_long(m, r, 0x0CD3CCu);                        /* 0x0CD3C8 bsr $cd432 */
    ea_cd432(m, r);
    if ((int8_t)rd8(m, a4) < 0)                        /* 0x0CD3CC tst.b (a4) ; bmi */
        goto emit;
    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0x3B00)        /* 0x0CD3D0 cmpi.w #$3b00 ; bge */
        goto resetv;

    push_long(m, r, 0x0CD3DEu);                        /* 0x0CD3D8 jsr $1338.l */
    Ea_001338(m, r);
    d0 = (uint16_t)((uint16_t)r->d[0] & 0x0003u);      /* 0x0CD3DE andi.w #3,d0 */
    r->d[0] = set_word(r->d[0], d0);
    if (d0 != 0u)                                      /* 0x0CD3E2 bne */
        goto resetv;

    wr16(m, a4 + 2u, 0u);                              /* 0x0CD3E4 clr.w $2(a4) */
    wr32(m, a4 + 4u, 0x0CD4C2u);                       /* 0x0CD3E8 move.l #$cd4c2,$4(a4) */
    push_long(m, r, 0x0CD3F4u);                        /* 0x0CD3F0 bsr $cd404 */
    ea_cd404(m, r);
    wr8(m, a4 + 1u, 0u);                               /* 0x0CD3F4 sf.b $1(a4) */
    goto emit;                                         /* 0x0CD3F8 bra */

resetv:                                                /* 0x0CD3FA */
    push_long(m, r, 0x0CD3FEu);                        /* 0x0CD3FA bsr $cd42a */
    ea_cd42a(m, r);

emit:                                                  /* 0x0CD3FE */
    push_long(m, r, 0x0CD402u);                        /* 0x0CD3FE bsr $cd462 */
    ea_cd462(m, r);
    r->a[7] += 4u;                                     /* 0x0CD402 rts */
}

int Ea_0CD1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w;

    wr8(m, a4, 0xFFu);                                 /* 0x0CD1CE st.b (a4) */
    w = (uint16_t)(rd16(m, a4 + 8u) + 0x2A00u);        /* 0x0CD1D0 move.w $8(a4),d0 ; addi.w #$2a00 */
    w = (uint16_t)(w & 0x3FFFu);                       /* 0x0CD1D8 andi.w #$3fff,d0 */
    w = (uint16_t)(w - 0x2A00u);                       /* 0x0CD1DC subi.w #$2a00,d0 */
    wr16(m, a4 + 8u, w);                               /* 0x0CD1E0 move.w d0,$8(a4) */

    r->d[0] = 0u;                                      /* 0x0CD1E4 moveq #$0,d0 */
    r->d[0] = (uint16_t)rd8(m, a4 + 1u);               /* 0x0CD1E6 move.b $1(a4),d0 */
    a0 = rd32(m, 0x0CD1F6u + r->d[0] * 4u);            /* 0x0CD1EA movea.l $cd1f6(pc,d0.w),a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0CD1F4u);                        /* 0x0CD1F2 jsr (a0) */
    switch (a0) {
    case 0x0CD206u: ea_cd206(m, r); break;             /* table entry 0 */
    case 0x0CD2A0u: ea_cd2a0(m, r); break;             /* table entry 1 */
    case 0x0CD2E8u: ea_cd2e8(m, r); break;             /* table entry 2 */
    case 0x0CD396u: ea_cd396(m, r); break;             /* table entry 3 */
    default:
        r->a[7] -= 4u;                                 /* target not decompiled */
        return -1;
    }
    r->a[7] += 4u;                                     /* 0x0CD1F4 rts */
    return 0;
}
