/* ROM 0x0C322A: the player object's per-frame main (state machine tick). It
 * latches A6 into D5, runs the animation/input/shadow/motion helpers, queues
 * the A4+0x848 alternate tick unless it is set, then the frame's action chain:
 * 0x0C3D90 (hit effect), 0x0C2062 (death), and unless A5+0x1BEE is set either
 * the 0x0C216E..0x0C2216 walk/landing branch or the 0x0C20D6..0x0C2204 one,
 * each entering the new state through the 0xC21EC/0xC21F8 table. It closes
 * with 0x0C2416 (frame events), 0x0C2706 (contact) and jumps into 0x0C24D4. */
#include "ea_auto.h"

static void h_2F3A(const f3mem_t *m, f3regs_t *r);
static void h_0034A0(const f3mem_t *m, f3regs_t *r);
static void h_14FD1A(const f3mem_t *m, f3regs_t *r);
static void h_14FD52(const f3mem_t *m, f3regs_t *r);

/* cmp2.w with signed bounds at addr (reversed range allowed): 1 = outside. */
static int h_cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0BD516: probe one tile; D0.b = 0xFF when the tile's top bit is set. */
static uint32_t h_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0, tmp;
    int16_t d0, d1;

    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));
    d0 = (int16_t)(d0 >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {    /* 0x0BD520 bcc */
        r->d[0] = 0u;
        return 0u;
    }
    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));
    d1 = (int16_t)(d1 >> 1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {    /* 0x0BD52C bcc */
        r->d[0] = 0u;
        return 0u;
    }
    tmp = (uint32_t)(int32_t)d0;                    /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (int32_t)d1 * 2);
    tmp = (tmp & 0xFFFF0000u)
          | (uint16_t)(((rd8(m, a0) & 0x80u) != 0u) ? 0xFFFFu : 0x0000u);
    r->d[0] = tmp;
    r->a[0] = a0;                                   /* 0x0BD534 movea.l */
    return tmp;
}

/* 0x0BD546: D0 = 0 nothing, 1 body box hit, 2 extra box hit (D0/D1 restored
 * on the early return, as its movem.w does). */
static uint32_t h_BD546(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t in_d0 = r->d[0], in_d1 = r->d[1];
    uint32_t res, d2, a1, a0;

    push_long(m, r, 0x0BD54Cu);                     /* 0x0BD54A bsr $bd516 */
    res = h_BD516(m, r, a5);
    r->d[0] = in_d0;                                /* 0x0BD54C movem.w (a7)+ */
    r->d[1] = in_d1;
    if ((uint16_t)res != 0u)                        /* 0x0BD550 bne */
        return res;
    if ((int16_t)rd16(m, 0x41B818u) < 0)            /* 0x0BD552/0x0BD558 bmi */
        return 0u;
    d2 = rd16(m, 0x41B818u);                        /* 0x0BD55E */
    a1 = 0x41B81Cu;                                 /* 0x0BD564 lea.l */
    for (;;) {
        a0 = rd32(m, a1);                           /* 0x0BD56A movea.l (a1)+ */
        a1 += 4u;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; bcs $bd57c */
        if ((uint16_t)in_d0 >= rd16(m, a0 + 0x34u)      /* inside first box */
            && (uint16_t)in_d0 <= rd16(m, a0 + 0x36u)
            && (uint16_t)in_d1 >= rd16(m, a0 + 0x3Cu)
            && (uint16_t)in_d1 <= rd16(m, a0 + 0x3Eu))
            return 1u;                              /* 0x0BD5A6 moveq #$1 */
        if (rd32(m, a0 + 0x24u) != 0u            /* 0x0BD57C tst.l/beq */
            && !h_cmp2_out(m, a0 + 0x24u, (uint16_t)in_d0)   /* 0x0BD582 bcs */
            && !h_cmp2_out(m, a0 + 0x2Cu, (uint16_t)in_d1))  /* 0x0BD58A bcc */
            return 2u;                              /* 0x0BD59E moveq #$2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        if ((uint16_t)d2 == 0xFFFFu)                /* 0x0BD592 dbra */
            break;
    }
    return 0u;                                      /* 0x0BD59A moveq #$0 */
}

/* 0x0BDE8C: D0 = high nibble of the tile cell the (D0,D1) position falls in. */
static uint32_t h_BDE8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t d0, d1;

    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x09A6u));  /* 0x0BDE8C */
    d1 = (int16_t)(d1 >> 3);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x09AAu)) {    /* 0x0BDE92 bcc */
        r->d[0] = 0u;                               /* 0x0BDEB4 moveq #0 */
        return 0u;
    }
    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x09A4u));
    d0 = (int16_t)(d0 >> 3);
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x09A8u)) {    /* 0x0BDE9E bcc */
        r->d[0] = 0u;
        return 0u;
    }
    /* 0x0BDEA4 ext.l d0 ; lsl.l #$2,d0 (overwritten by the bfextu) */
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) + (uint32_t)((int32_t)d1 * 4));
    r->a[0] = a0;
    /* 0x0BDEAE bfextu (a0){0:4},d0 */
    r->d[0] = (uint32_t)rd8(m, a0) >> 4;
    return r->d[0];
}

/* 0x0BFA46 call frame: template, pair index, mirror flag -> D0/D1 (words). */
static void h_bfa46(const f3mem_t *m, f3regs_t *r, uint32_t tpl, uint16_t sel,
                    uint16_t mirror, uint32_t ret)
{
    const uint32_t sp = r->a[7];

    push_word(m, r, mirror);
    push_word(m, r, sel);
    push_long(m, r, tpl);
    push_long(m, r, ret);
    (void)Ea_0BFA46(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, sp - 8u));
    r->d[1] = set_word(r->d[1], rd16(m, sp - 6u));
    r->a[7] = sp;
}

/* 0x0C1A8C: apply the A4+0x48/0x4A velocity to A4+0xA0/A4+0xA4. */
static void h_C1A8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x48u));   /* 0x0C1A8C */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));   /* 0x0C1A90 */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + (uint16_t)r->d[0]));
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + (uint16_t)r->d[1]));
}

/* 0xC03F6: move A4+0xA0/A4+0xA4 by the frame record's +0x22/+0x26 words. */
static void h_C03F6(const f3mem_t *m, uint32_t a4)
{
    uint32_t rec = rd32(m, a4 + 0x9Cu);
    uint16_t d0;

    d0 = rd16(m, rec + 0x22u);                      /* 0x0C03F6 */
    if (rd16(m, a4 + 0x6Au) != 0u)                  /* 0x0C03FE beq */
        d0 = (uint16_t)(0u - d0);                   /* 0x0C0404 neg.w */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + d0));
    d0 = rd16(m, rec + 0x26u);                      /* 0x0C040A */
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + d0));
}

/* 0xC0416: while grounded (A4+0x86 >= 0) the +0xC2/+0xC6 step is cleared. */
static void h_C0416(const f3mem_t *m, uint32_t a4)
{
    if ((int16_t)rd16(m, a4 + 0x86u) < 0)           /* 0x0C0416 bmi */
        return;
    wr32(m, a4 + 0xC2u, 0u);                        /* 0x0C041C clr.l */
    wr32(m, a4 + 0xC6u, 0u);                        /* 0x0C0420 */
}

/* 0xC0426: seed the +0xC2/+0xC6 step from the frame record (+0x22/+0x26),
 * folding in A4+0x48/0x4A when the record asks for it (bit 10). */
static void h_C0426(const f3mem_t *m, uint32_t a4)
{
    uint32_t rec = rd32(m, a4 + 0x9Cu);
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x80u) == 0u)                  /* 0x0C0426 beq */
        return;
    if ((int16_t)rd16(m, a4 + 0x86u) < 0)           /* 0x0C042C bmi */
        return;
    wr16(m, a4 + 0xA2u, 0u);                        /* 0x0C0432 */
    wr16(m, a4 + 0xA6u, 0u);                        /* 0x0C0436 */
    wr32(m, a4 + 0xC2u, rd32(m, rec + 0x22u));      /* 0x0C043A move.l ([..],$22) */
    wr32(m, a4 + 0xC6u, rd32(m, rec + 0x26u));      /* 0x0C0444 */
    if (rd16(m, a4 + 0x6Au) != 0u)                  /* 0x0C044E beq */
        wr32(m, a4 + 0xC2u, 0u - rd32(m, a4 + 0xC2u));  /* 0x0C0454 neg.l */
    d0 = rd32(m, rd32(m, a4 + 0xAEu) + 0x0Cu);      /* 0x0C0458 */
    d0 &= 0x400u;                                   /* 0x0C0460 andi.l */
    if (d0 == 0u)                                   /* 0x0C0466 beq */
        return;
    d0 = rd32(m, a4 + 0x48u);                       /* 0x0C0468 */
    d1 = rd32(m, a4 + 0x4Au);                       /* 0x0C046C */
    d0 &= 0xFFFF0000u;                              /* 0x0C0470 clr.w */
    d1 &= 0xFFFF0000u;                              /* 0x0C0472 clr.w */
    wr32(m, a4 + 0xC2u, rd32(m, a4 + 0xC2u) + d0);  /* 0x0C0474 */
    wr32(m, a4 + 0xC6u, rd32(m, a4 + 0xC6u) + d1);  /* 0x0C0478 */
    wr32(m, a4 + 0x42u, 0u);                        /* 0x0C047C */
    wr16(m, a4 + 0x48u, 0u);                        /* 0x0C0480 */
    wr16(m, a4 + 0x4Au, 0u);                        /* 0x0C0484 */
}

/* 0xC0488: apply the +0xC2/+0xC6 step (with gravity on +0xC6). */
static void h_C0488(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t d0;

    wr32(m, a4 + 0xC6u, rd32(m, a4 + 0xC6u) + 0x2000u);  /* 0x0C0488 */
    d0 = rd32(m, a4 + 0xC2u);
    wr32(m, a4 + 0xA0u, rd32(m, a4 + 0xA0u) + d0);      /* 0x0C0494 */
    d0 = rd32(m, a4 + 0xC6u);
    wr32(m, a4 + 0xA4u, rd32(m, a4 + 0xA4u) + d0);      /* 0x0C049C */
    r->d[0] = d0;                                   /* add.l leaves D0 = step */
}

/* 0x0C03CC: dispatch on bits {14:2} of the frame record's +0x20 word. */
static void h_C03CC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t base = rd32(m, a4 + 0x9Cu) + 0x20u;
    uint32_t idx = (uint32_t)(rd8(m, base + 1u) >> 6) & 3u;   /* 0x0C03CC bfextu */
    uint32_t target = rd32(m, 0xC03E0u + idx * 4u);           /* 0x0C03D6 jmp */

    if (target == 0xC03F0u) {                       /* entry 0 */
        if (rd16(m, a4 + 0x80u) != 0u)
            h_C03F6(m, a4);
        h_C0416(m, a4);
    } else if (target == 0xC0488u) {                /* entry 1 */
        h_C0488(m, r, a4);
    } else if (target == 0xC03F6u) {                /* entry 2 */
        h_C03F6(m, a4);
        h_C0416(m, a4);
    } else if (target == 0xC0426u) {                /* entry 3 */
        h_C0426(m, a4);
        h_C0488(m, r, a4);
    }
}

/* 0x0C04A2: clamp the A4+0x8E..0x94 sprite offsets of the current frame. */
static void h_C04A2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, rec = rd32(m, a4 + 0x9Cu);
    uint32_t d0, d1, d2, d3, d4;

    if (rd16(m, rd32(m, a4 + 0x72u) + 0x0Cu) != 0u) {   /* 0x0C04A2 beq */
        a0 = rec + 0x1Cu;                           /* 0x0C04AC */
        r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)rd8(m, a0));
        a0++;
        r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)rd8(m, a0));
        a0++;
        r->d[2] = set_word(r->d[2], rd16(m, a0));   /* 0x0C04B8 move.w (a0)+,d2 */
        d0 = (uint16_t)(int16_t)(uint8_t)r->d[0];   /* 0x0C04BA ext.w d0 */
        d1 = (uint16_t)(int16_t)(uint8_t)r->d[1];
        d2 = (uint16_t)(int16_t)(uint16_t)r->d[2];
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        d0 = (uint16_t)(d0 + d1);                   /* 0x0C04C0 add.w */
        d0 = (uint16_t)((int16_t)d0 >> 1);          /* 0x0C04C2 asr.w #1 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        if (rd16(m, a4 + 0x6Au) != 0u) {            /* 0x0C04C4 beq */
            uint32_t frame = rd32(m, rec);
            uint16_t w = rd16(m, frame + 2u);       /* 0x0C04D0 move.w $2(a0),d1 */
            w = (uint16_t)(w + 1u);                 /* 0x0C04D4 */
            w = (uint16_t)(w << 4);                 /* 0x0C04D6 */
            w = (uint16_t)(w - 1u);                 /* 0x0C04D8 */
            d0 = (uint16_t)(0u - d0);               /* 0x0C04DA neg.w */
            d0 = (uint16_t)(d0 + w);                /* 0x0C04DC */
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
        }
        wr16(m, a4 + 0x8Eu, (uint16_t)d0);          /* 0x0C04DE */
        wr16(m, a4 + 0x90u, (uint16_t)d2);          /* 0x0C04E2 */
        wr16(m, a4 + 0x92u, (uint16_t)d0);          /* 0x0C04E6 */
        wr16(m, a4 + 0x94u, (uint16_t)d2);          /* 0x0C04EA */
        return;                                     /* 0x0C04EE rts */
    }

    /* 0x0C04F0 */
    d3 = rd16(m, rec + 8u);                         /* move.w ([$9c,a4],$8),d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    if ((uint16_t)d3 <= 3u && rd16(m, a4 + 0x6Au) != 0u)
        d3 = (uint16_t)(d3 ^ 1u);                   /* 0x0C0504 eori.w #$1 */
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    h_bfa46(m, r, rec, (uint16_t)d3, rd16(m, a4 + 0x6Au), 0x0C0518u);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    d2 = rd16(m, a4 + 0xE6u);                       /* 0x0C051E */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0xEEu)) /* 0x0C0522 ble */
        d2 = rd16(m, a4 + 0xEEu);
    if ((int16_t)d0 < (int16_t)d2)                  /* 0x0C052C bge */
        d0 = d2;
    d2 = rd16(m, a4 + 0xE8u);                       /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0xF0u)) /* 0x0C0536 bge */
        d2 = rd16(m, a4 + 0xF0u);
    if ((int16_t)d0 > (int16_t)d2)                  /* 0x0C0540 ble */
        d0 = d2;
    wr16(m, a4 + 0x8Eu, d0);                        /* 0x0C0546 */
    wr16(m, a4 + 0x90u, d1);                        /* 0x0C054A */
    r->d[0] = set_word(r->d[0], d0);
    d4 = (uint16_t)r->d[4];                         /* the caller's D4 */
    if ((uint16_t)d4 > 3u)                          /* 0x0C054E bhi */
        goto L_C0598;
    d4 = (uint16_t)(d4 ^ 1u);                       /* 0x0C0556 eori.w #$1 */
    r->d[4] = set_word(r->d[4], d4);
    h_bfa46(m, r, rec, d4, rd16(m, a4 + 0x6Au), 0x0C056Au);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    d2 = rd16(m, a4 + 0xE6u);                       /* 0x0C0570 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0xEEu))
        d2 = rd16(m, a4 + 0xEEu);
    if ((int16_t)d0 < (int16_t)d2)
        d0 = d2;
    d2 = rd16(m, a4 + 0xE8u);                       /* 0x0C0584 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0xF0u))
        d2 = rd16(m, a4 + 0xF0u);
    if ((int16_t)d0 > (int16_t)d2)
        d0 = d2;
    r->d[0] = set_word(r->d[0], d0);
L_C0598:
    wr16(m, a4 + 0x92u, d0);                        /* 0x0C0598 */
    wr16(m, a4 + 0x94u, d1);                        /* 0x0C059C */
}

/* 0x0C0196: skip 0x0C019E while A4+0x7E is pending. */
static void h_C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x7Eu) != 0u)             /* 0x0C0196 bne */
        return;                                     /* 0x0C03CA rts */
    push_long(m, r, 0x0C03CAu);
    (void)Ea_0C019E(m, r);
}

/* 0x0BFB20: run the object's script chain at A4+0x72. Returns -1 when the
 * chain reaches a script entry whose target is not translated here. */
static int h_BFB20(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3, a0, d0, d1, d4, d2, d3;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0]);  /* movem.l d0/a0/a3 saved */
    if ((int32_t)rd32(m, a4 + 0x9Cu) <= 0) {        /* 0x0BFB24 tst.l/ble */
        r->d[0] = 0u;                               /* 0x0BFC4E moveq #$0 */
        return 0;
    }
    a3 = rd32(m, a4 + 0x72u) + 4u;                  /* 0x0BFB2C lea.l ([$72,a4],$4) */
    if (rd16(m, a4 + 0x7Au) != 0u) {                /* 0x0BFB34 beq */
        /* 0x0BFB3A bftst ([$9c,a4],$20){11:1} */
        uint32_t p = rd32(m, a4 + 0x9Cu) + 0x20u;
        if ((rd8(m, p + 1u) & 0x10u) != 0u)         /* 0x0BFB44 bne */
            goto L_BFB7A;
    }
    for (;;) {
        a3 += 0x0Au;                                /* 0x0BFB46 lea.l $a(a3),a3 */
        if ((int16_t)rd16(m, a3) < 0) {             /* 0x0BFB4A bmi */
            r->d[0] = 0u;                           /* 0x0BFC4E moveq #$0 */
            return 0;
        }
        /* 0x0BFB50 jsr (a3): the script entry's target routine is data-driven */
        return -1;
        wr32(m, a4 + 0x76u, rd32(m, a3 + 4u));      /* 0x0BFB56 */
        wr16(m, a4 + 0x7Au, 0xFFFFu);               /* 0x0BFB5C */
        d0 = rd16(m, a3 + 8u);                      /* 0x0BFB62 */
        d0 &= 2u;                                   /* 0x0BFB66 andi.w */
        if (d0 != 0u)                               /* 0x0BFB6A bne */
            goto L_BFB7A;
        {
            uint32_t p = rd32(m, a4 + 0x9Cu) + 0x20u;
            if ((rd8(m, p + 1u) & 0x10u) == 0u) {   /* 0x0BFB76 beq */
                r->d[0] = 0u;
                return 0;
            }
        }
        break;
    }
L_BFB7A:
    wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x6Au));       /* 0x0BFB7A */
    wr32(m, a4 + 0xAAu, rd32(m, a4 + 0x9Cu));       /* 0x0BFB80 */
    if (rd16(m, a4 + 0x7Cu) != 0u)                  /* 0x0BFB86 beq */
        wr16(m, a4 + 0x6Au,                      /* 0x0BFB8C eori.w #$1 */
             (uint16_t)(rd16(m, a4 + 0x6Au) ^ 1u));
    wr16(m, a4 + 0x7Cu, 0u);                        /* 0x0BFB92 clr.w */
    wr16(m, a4 + 0x80u, 0xFFFFu);                   /* 0x0BFB96 */
    a0 = rd32(m, a4 + 0x76u);                       /* 0x0BFB9C */
    wr32(m, a4 + 0x72u, a0);                        /* 0x0BFBA0 */
    wr32(m, a4 + 0x76u, rd32(m, a0 + 8u));          /* 0x0BFBA4 */
    wr16(m, a4 + 0x82u, 0u);                        /* 0x0BFBAA clr.w */
    a0 = rd32(m, a4 + 0x72u);                       /* 0x0BFBAE */
    wr16(m, a4 + 0x7Eu, 0xFFFFu);                   /* 0x0BFBB4 */
    wr16(m, a4 + 0x834u, 0u);                       /* 0x0BFBBA clr.w */
    wr16(m, a4 + 0x7Au, 0u);                        /* 0x0BFBBE clr.w */
    wr32(m, a4 + 0xAEu, a0);                        /* 0x0BFBC2 */
    d1 = rd16(m, a4 + 0xB2u);                       /* 0x0BFBC6 */
    d1 = (uint16_t)(d1 << 2);                       /* 0x0BFBCA lsl.w #$2 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    a0 = rd32(m, a0 + (int32_t)(int16_t)(uint16_t)d1);  /* 0x0BFBCC */
    wr32(m, a4 + 0x9Cu, a0);                        /* 0x0BFBD0 */
    /* 0x0BFBD4 bftst $20(a0){10:1} ; sne.b d0 ; andi.w #$1,d0 ; or.w d0,$7c */
    d0 = ((rd8(m, a0 + 0x21u) & 0x20u) != 0u) ? 1u : 0u;
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) | (uint16_t)d0));
    wr16(m, a4 + 0x84u, rd16(m, a0 + 4u));          /* 0x0BFBE4 */
    d4 = rd16(m, rd32(m, a4 + 0x9Cu) + 8u);         /* 0x0BFBEA */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);
    if ((uint16_t)d4 <= 3u && rd16(m, a4 + 0x6Au) != 0u)
        d4 = (uint16_t)(d4 ^ 1u);                   /* 0x0BFBFE eori.w */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);
    h_bfa46(m, r, rd32(m, a4 + 0xAAu), (uint16_t)d4,
            rd16(m, a4 + 0xA8u), 0x0BFC12u);        /* 0x0BFC0C jsr $bfa46 */
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    h_bfa46(m, r, rd32(m, a4 + 0x9Cu), (uint16_t)d4,
            rd16(m, a4 + 0x6Au), 0x0BFC28u);        /* 0x0BFC22 jsr $bfa46 */
    d2 = (uint16_t)r->d[0];
    d3 = (uint16_t)r->d[1];
    d0 = (uint16_t)(d0 - d2);                       /* 0x0BFC2E sub.w d2,d0 */
    d1 = (uint16_t)(d1 - d3);                       /* 0x0BFC30 */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + d0));  /* 0x0BFC32 */
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + d1));  /* 0x0BFC36 */
    r->d[0] = set_word(r->d[0], d0);
    push_long(m, r, 0x0BFC3Eu);                     /* 0x0BFC3A bsr $bfa96 */
    (void)Ea_0BFA96(m, r);
    push_long(m, r, 0x0BFC42u);                     /* 0x0BFC3E bsr $c019e */
    (void)Ea_0C019E(m, r);
    push_long(m, r, 0x0BFC46u);                     /* 0x0BFC42 bsr $c04a2 */
    h_C04A2(m, r);
    r->d[0] = 0xFFFFFFFFu;                          /* 0x0BFC46 moveq #$ff,d0 */
    return 0;
}

/* 0x0C20D6: can the object walk to its A4+0x66 step? D2.w = -1 when it can. */
static uint32_t h_C20D6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3;

    r->d[2] = 0u;                                   /* 0x0C216A moveq #$0,d2 */
    if (rd32(m, a4 + 0x9Cu) == 0u)                  /* 0x0C20D6 beq */
        return 0u;
    if ((int16_t)rd16(m, a4 + 0x86u) < 0)           /* 0x0C20DE bmi */
        return 0u;
    if ((int32_t)rd32(m, a4 + 0x42u) <= 0)          /* 0x0C20E6 ble */
        return 0u;
    if (rd16(m, a4 + 0x46u) != 0u)                  /* 0x0C20EC bne */
        return 0u;
    d2 = (uint16_t)(rd16(m, a4 + 0xE2u) + rd16(m, a4 + 0xA0u));  /* 0x0C20F2 */
    d3 = rd16(m, a4 + 0x66u);                       /* 0x0C20FA */
    d0 = rd32(m, rd32(m, a4 + 0xAEu) + 0x0Cu);      /* 0x0C20FE */
    d0 &= 0x2000u;                                  /* 0x0C2106 andi.l */
    if (d0 != 0u) {                                 /* 0x0C210C beq */
        if (rd16(m, a4 + 0x6Au) == 0u)              /* 0x0C210E bne */
            d2 = (uint16_t)(d2 - 6u);               /* 0x0C2114 subq.w #$6 */
        else
            d2 = (uint16_t)(d2 + 6u);               /* 0x0C2118 addq.w #$6 */
    }
    d1 = (uint16_t)(d3 + 1u);                       /* 0x0C211A/0x0C211E */
    r->d[0] = set_word(r->d[0], (uint16_t)d2);
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0C2126u);                     /* 0x0C2120 jsr $bd8ce */
    (void)Ea_0BD8CE(m, r);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)(rd16(m, a4 + 0xEAu) + rd16(m, a4 + 0xA4u));  /* 0x0C2126 */
    d1 = (uint16_t)(d1 - 1u);                       /* 0x0C212E */
    if ((int16_t)d1 > (int16_t)d0)                  /* 0x0C2130 bgt */
        return 0u;
    d3 = (uint16_t)(d3 - d0);                       /* 0x0C2134 */
    r->d[1] = set_word(r->d[1], (uint16_t)d0);      /* 0x0C2136 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)d2);      /* 0x0C2138 */
    push_long(m, r, 0x0C2140u);                     /* 0x0C213A jsr $bd546 */
    (void)h_BD546(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0)             /* 0x0C2140 bpl */
        return 0u;
    d1 = (uint16_t)(rd16(m, a4 + 0xF4u) + rd16(m, a4 + 0xA4u));  /* 0x0C2142 */
    r->d[0] = set_word(r->d[0], (uint16_t)d2);      /* 0x0C214A move.w d2,d0 */
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0C2152u);                     /* 0x0C214C jsr $bd546 */
    (void)h_BD546(m, r);
    if ((int16_t)(uint16_t)r->d[0] <= 0)            /* 0x0C2152 ble */
        return 0u;
    d0 = (uint16_t)((uint16_t)r->d[0] - 2u);        /* 0x0C2154 subq.w #$2 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    if (d0 != 0u)                                   /* 0x0C2156 bne */
        return 0u;
    if (rd16(m, r->a[0] + 4u) == 0u)                /* 0x0C2158 beq */
        return 0u;
    if ((int16_t)rd16(m, r->a[0] + 0x1Eu) >= 0)     /* 0x0C215E bge */
        return 0u;
    r->d[3] = set_word(r->d[3], (uint16_t)(0u - d3));   /* 0x0C2164 neg.w d3 */
    r->d[2] = 0xFFFFFFFFu;                          /* 0x0C2166 moveq #$ff,d2 */
    (void)a5;
    return 1u;
}

/* 0x0C2226 body shared by 0x0C2204 / 0x0C2216. */
static void h_C2226(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a3 = r->a[3];
    uint32_t d0, d1, d2, d3, d4;

    wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x6Au));       /* 0x0C2226 */
    wr32(m, a4 + 0xAAu, rd32(m, a4 + 0x9Cu));       /* 0x0C222C */
    wr16(m, a4 + 0x7Cu, 0u);                        /* 0x0C2232 */
    wr16(m, a4 + 0x80u, 0xFFFFu);                   /* 0x0C2236 */
    wr32(m, a4 + 0x76u, rd32(m, a0 + 8u));          /* 0x0C223C */
    a0 = rd32(m, a4 + 0x72u);                       /* 0x0C2242 */
    wr16(m, a4 + 0x7Eu, 0xFFFFu);                   /* 0x0C2248 */
    wr16(m, a4 + 0x834u, 0u);                       /* 0x0C224E */
    wr16(m, a4 + 0x7Au, 0u);                        /* 0x0C2252 */
    d4 = 0u;                                        /* 0x0C2256 moveq #$0,d4 */
    d3 = (uint16_t)r->d[3];
    if ((int16_t)rd16(m, a3 + 2u) < 0) {            /* 0x0C2258 bpl */
        /* 0x0C225E move.l $42(a4),d0 ; 0x0C2262 cmp.l $42(a4),d0 (equal) */
        d0 = rd32(m, a3 + 0xAEu);
        d0 = rd32(m, d0 + 0x0Cu);                   /* 0x0C2268 */
        d0 &= 0x4000u;                              /* 0x0C2270 andi.l */
        if (d0 != 0u) {                             /* 0x0C2276 beq */
            d4 = 0xFFu;                             /* 0x0C2278 moveq #$ff */
            d3 = rd16(m, a3 + 0x82u);               /* 0x0C227A */
        }
    }
    wr16(m, a4 + 0x82u, (uint16_t)d3);              /* 0x0C227E */
    d3 = (uint16_t)((int32_t)(int16_t)d3 * 0x10);   /* 0x0C2282 muls.w #$10 */
    a0 += (uint32_t)(int32_t)(int16_t)d3;           /* 0x0C2286 adda.w d3,a0 */
    wr32(m, a4 + 0xAEu, a0);                        /* 0x0C2288 */
    a0 = rd32(m, a0);                               /* 0x0C228C movea.l (a0),a0 */
    wr32(m, a4 + 0x9Cu, a0);                        /* 0x0C228E */
    wr16(m, a4 + 0x84u, rd16(m, a0 + 4u));          /* 0x0C2292 */
    if (d4 != 0u) {                                 /* 0x0C2298 beq */
        wr16(m, a4 + 0x84u, rd16(m, a3 + 0x84u));   /* 0x0C229C */
        d0 = rd16(m, a4 + 4u);                      /* 0x0C22A2 */
        if ((uint16_t)d0 != rd16(m, r->a[5] + 0x97Eu))  /* 0x0C22A6 beq */
            wr16(m, a4 + 0x84u, (uint16_t)(rd16(m, a4 + 0x84u) + 1u)); /* 0x0C22AC */
    }
    wr16(m, a4 + 0x7Cu, 0u);                        /* 0x0C22B0 */
    d4 = 4u;                                        /* 0x0C22B4 moveq #$4,d4 */
    h_bfa46(m, r, rd32(m, a4 + 0xAAu), 4u, rd16(m, a4 + 0xA8u), 0x0C22C6u);
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    h_bfa46(m, r, rd32(m, a4 + 0x9Cu), 4u, rd16(m, a4 + 0x6Au), 0x0C22DCu);
    d2 = (uint16_t)r->d[0];
    d3 = (uint16_t)r->d[1];
    d0 = (uint16_t)(d0 - d2);                       /* 0x0C22E2 sub.w d2,d0 */
    wr16(m, a4 + 0xA0u, (uint16_t)(rd16(m, a4 + 0xA0u) + d0));  /* 0x0C22E4 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = rd16(m, a4 + 0xF4u);                       /* 0x0C22EA */
    h_bfa46(m, r, rd32(m, a4 + 0x9Cu), 2u, rd16(m, a4 + 0x6Au), 0x0C22FEu);
    d2 = (uint16_t)r->d[0];
    d3 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 - d3);                       /* 0x0C2304 sub.w d3,d1 */
    wr16(m, a4 + 0xA4u, (uint16_t)(rd16(m, a4 + 0xA4u) + d1));  /* 0x0C2306 */
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0C230Eu);                     /* 0x0C230A bsr $bfa96 */
    (void)Ea_0BFA96(m, r);
    push_long(m, r, 0x0C2312u);                     /* 0x0C230E bsr $c019e */
    (void)Ea_0C019E(m, r);
    push_long(m, r, 0x0C2316u);                     /* 0x0C2312 bsr $c04a2 */
    h_C04A2(m, r);
    r->d[0] = 0xFFFFFFFFu;                          /* 0x0C2316 moveq #$ff,d0 */
}

/* 0x0C2216 / 0x0C2204: enter the state whose table entry is at A4+0x4E. */
static void h_C2216(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, d0;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Eu));   /* 0x0C221A */
    d0 = (uint16_t)r->d[0];
    a0 = rd32(m, table + (uint32_t)((int32_t)(int16_t)d0 * 4));  /* 0x0C221E */
    wr32(m, a4 + 0x72u, a0);                        /* 0x0C2222 */
    h_C2226(m, r, a0);
}

/* 0x0C2416: frame events — pick the A4+0x4E sound/frame entry and publish it. */
static void h_C2416(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t rec = rd32(m, a4 + 0x9Cu);
    uint32_t a1, d0, d1, d2, d3;

    push_long(m, r, 0x0C241Au);                     /* 0x0C2416 bsr $c25a6 */
    (void)Ea_0C25A6(m, r);
    wr16(m, a4 + 0x846u, 0u);                       /* 0x0C241A */
    if ((int16_t)rd16(m, a4 + 0x70u) >= 0)          /* 0x0C241E bmi */
        wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) - 1u));  /* 0x0C2424 */
    if (rd16(m, a4 + 0x80u) == 0u)                  /* 0x0C2428 beq.w */
        goto L_C24CC;
    if ((rd8(m, rec + 0x21u) & 0x40u) == 0u)        /* 0x0C2430 bftst {9:1} */
        goto L_C24CC;
    if ((int16_t)rd16(m, rec + 0x2Eu) < 0) {        /* 0x0C243E bpl */
        if ((int16_t)rd16(m, a4 + 0x70u) < 0)       /* 0x0C2448 bmi.w */
            goto L_C24CC;
        wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));  /* 0x0C2450 */
        wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));  /* 0x0C2456 */
        wr16(m, a4 + 0x70u, 0xFFFFu);               /* 0x0C245C */
    }
    {
        uint32_t p = rd32(m, rec + 0x2Au);          /* 0x0C2462 */
        a1 = p;                                     /* movea.l ([$9c,a4],$2a),a1 */
        d1 = rd16(m, a1);                           /* 0x0C246A move.w (a1)+,d1 */
        a1 += 2u;
        if (d1 != 0u) {                             /* 0x0C246C beq */
            d0 = rd16(m, a5 - 0x785Eu);             /* 0x0C246E */
            d0 = (uint16_t)((d0 >> 8) | (d0 << 8)); /* 0x0C2472 rol.w #$8 */
            d0 = (uint16_t)((d0 * (uint16_t)d1) & 0xFFFFu);  /* 0x0C2474 mulu.w */
            d0 = (d0 << 16) | (d0 >> 16);           /* 0x0C2476 swap */
            d0 = (uint16_t)(d0 << 3);               /* 0x0C2478 lsl.w #$3 */
            if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0) <= 0)  /* 0x0C247A ble.w */
                goto L_C24CC;
            a1 += (uint32_t)(int32_t)(int16_t)d0;   /* 0x0C2482 adda.w d0,a1 */
        }
        d0 = rd16(m, a4 + 4u);                      /* 0x0C2484 */
        a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 4);  /* 0x0C2488 */
        r->a[1] = a1;
        d1 = rd16(m, a4 + 0x82Eu);                  /* 0x0C248C */
        r->d[0] = set_word(r->d[0], (uint16_t)rd16(m, a4 + 0x82Cu));  /* 0x0C2490 */
        r->d[1] = set_word(r->d[1], d1);
        push_long(m, r, 0x0C249Au);                 /* 0x0C2494 jsr $bde8c */
        (void)h_BDE8C(m, r);
        d0 = (uint16_t)r->d[0];
        d3 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 2);  /* 0x0C249A */
        d2 = (uint16_t)(rd16(m, a4 + 0x82Cu) - rd16(m, a5 + 0x1BC8u));  /* 0x0C249E */
        d2 = (uint16_t)(d2 - 0xA0u);                /* 0x0C24A6 subi.w */
        d2 = (uint16_t)((int16_t)d2 >> 1);          /* 0x0C24AA asr.w #$1 */
        push_word(m, r, (uint16_t)d3);              /* 0x0C24AC */
        push_long(m, r, 0x0C24B4u);                 /* 0x0C24AE jsr $2f3a */
        h_2F3A(m, r);
        r->a[7] += 2u;                              /* 0x0C24B4 addq.l #$2 */
        if ((int16_t)rd16(m, rec + 0x30u) < 0) {    /* 0x0C24B6 bpl */
            push_word(m, r, (uint16_t)d2);          /* 0x0C24C0 */
            push_word(m, r, (uint16_t)d3);          /* 0x0C24C2 */
            push_long(m, r, 0x0C24CAu);             /* 0x0C24C4 jsr $34a0 */
            h_0034A0(m, r);
            r->a[7] += 4u;                          /* 0x0C24CA addq.l #$4 */
        }
    }
L_C24CC:
    wr16(m, a4 + 0x830u, rd16(m, a4 + 0x80u));      /* 0x0C24CC */
}

/* 0x0C2706: hand the object to 0x14FD52 when its frame record asks (bit 12). */
static void h_C2706(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, rd32(m, a4 + 0x72u));     /* 0x0C2706 */
    uint32_t d0 = rd32(m, a0 + 0x0Cu);              /* 0x0C270C */

    uint32_t d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a1s = r->a[1];

    r->a[0] = a0;                                   /* 0x0C2706 movea.l */
    {
    const uint32_t a0s = a0;                        /* movem.l saves this A0 */
    d0 &= 0x1000u;                                  /* 0x0C2710 */
    if (d0 == 0u)                                   /* 0x0C2716 beq */
        return;
    push_long(m, r, a4);                            /* 0x0C271C move.l a4,-(a7) */
    push_long(m, r, 0x0C2724u);                     /* 0x0C271E jsr $14fd52 */
    h_14FD52(m, r);
    r->a[7] += 4u;                                  /* 0x0C2724 addq.w #$4 */
    r->d[1] = d1;                                   /* 0x0C2726 movem.l (a7)+ */
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[4] = a4;
    }
}

/* 0x0C38F0: queue sound command from the 0xC38EA word table, index A4+0x4E. */
static void h_C38F0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t d3 = rd16(m, a4 + 0x4Eu);              /* 0x0C38F0 */

    d3 = rd16(m, 0xC38EAu + (uint32_t)((int32_t)(int16_t)d3 * 2));  /* 0x0C38F4 */
    push_word(m, r, d3);                            /* 0x0C38F8 */
    push_long(m, r, 0x0C3900u);                     /* 0x0C38FA jsr $2f3a */
    h_2F3A(m, r);
    r->a[7] += 2u;                                  /* 0x0C3900 addq.l #$2 */
}

/* 0x0C3D90: spawn the hit/impact effect record; D0 = 0xFF on a hit. */
static uint32_t h_C3D90(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t rec = rd32(m, a4 + 0x9Cu);
    uint32_t d0, d1, d2;

    if (rd16(m, a4 + 0x80u) == 0u)                  /* 0x0C3D90 beq.w */
        return 0u;
    if ((rd8(m, rec + 0x21u) & 0x08u) == 0u)        /* 0x0C3D98 bftst {12:1} */
        return 0u;
    d2 = rd16(m, a4 + 0x6Au);                       /* 0x0C3DA6 */
    h_bfa46(m, r, rec, 5u, (uint16_t)d2, 0x0C3DBAu);    /* 0x0C3DB4 jsr $bfa46 */
    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];
    d2 = (uint16_t)(d2 ^ 1u);                       /* 0x0C3DC0 eori.w #$1 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0xA0u));      /* 0x0C3DC4 */
    d1 = (uint16_t)(d1 + rd16(m, a4 + 0xA4u));      /* 0x0C3DC8 */
    push_long(m, r, a4);                            /* 0x0C3DCC */
    push_word(m, r, 1u);                            /* 0x0C3DCE */
    push_word(m, r, (uint16_t)d2);                  /* 0x0C3DD2 */
    push_word(m, r, (uint16_t)d1);                  /* 0x0C3DD4 */
    push_word(m, r, (uint16_t)d0);                  /* 0x0C3DD6 */
    push_long(m, r, 0x0C3DDEu);                     /* 0x0C3DD8 jsr $14fd1a */
    h_14FD1A(m, r);
    r->a[7] += 12u;                                 /* 0x0C3DDE lea.l $c(a7),a7 */
    {
        uint16_t v = (uint16_t)(rd16(m, a4 + 0xB4u) - 1u);  /* 0x0C3DE2 subq.w */
        wr16(m, a4 + 0xB4u, v);
        if ((int16_t)v <= 0) {                      /* 0x0C3DE6 bgt */
            wr16(m, a4 + 0xB4u, 0u);                /* 0x0C3DE8 */
            wr16(m, a4 + 0xB2u, 0u);                /* 0x0C3DEC */
        }
    }
    return 0xFFFFFFFFu;                             /* 0x0C3DF0 moveq #$ff */
}

/* 0x0011D2: publish the two sprite descriptors of the active layer. */
static void h_0011D2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x4000D8u;
    uint16_t v[10];
    unsigned i;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* 0x0011DC bne.w */
        v[0] = 0xF600; v[1] = 0xFF80; v[2] = 0xF700; v[3] = 0xF400; v[4] = 0xF800;
        v[5] = 0xF400; v[6] = 0xF900; v[7] = 0xFF80; v[8] = 0x0029; v[9] = 0x0018;
    } else {
        v[0] = 0xA600; v[1] = 0x8B80; v[2] = 0xA700; v[3] = 0x8000; v[4] = 0xA800;
        v[5] = 0x8000; v[6] = 0xA900; v[7] = 0x8B80; v[8] = 0x009E; v[9] = 0x0100;
    }
    for (i = 0; i < 10; i++) {
        wr16(m, a0, v[i]);
        a0 += 2u;
    }
}

/* 0x004F82: clear both sprite banks and reset the A5 sprite cursors. */
static void h_004F82(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = 0x600000u;
    uint32_t a1 = 0x608000u;
    uint16_t d0 = 0x7FFu;

    do {
        wr16(m, a0, 0u);                            /* 0x004F98 clr.w (a0) */
        wr16(m, a1, 0u);
        wr16(m, a0 + 2u, 0xFFFFu);                  /* 0x004F9C */
        wr16(m, a1 + 2u, 0xFFFFu);
        wr16(m, a0 + 4u, 0x0FF0u);                  /* 0x004FA8 */
        wr16(m, a1 + 4u, 0x0FF0u);
        wr16(m, a0 + 6u, 0x0FF0u);
        wr16(m, a1 + 6u, 0x0FF0u);
        wr16(m, a0 + 8u, 0u);                       /* 0x004FC0 */
        wr16(m, a1 + 8u, 0u);
        wr16(m, a0 + 0xAu, 0u);                     /* 0x004FC8 */
        wr16(m, a1 + 0xAu, 0u);
        wr16(m, a0 + 0xCu, 0u);                     /* 0x004FD0 */
        wr16(m, a1 + 0xCu, 0u);
        wr16(m, a0 + 0xEu, 0u);                     /* 0x004FD8 */
        wr16(m, a1 + 0xEu, 0u);
        a0 += 0x10u;                                /* 0x004FE0 */
        a1 += 0x10u;
        d0--;
    } while (d0 != 0xFFFFu);                        /* 0x004FE8 dbra */
    wr32(m, a5 + 0x1CE2u, 0x00600310u);             /* 0x004FEC */
    wr32(m, a5 + 0x1CE6u, 0x00600310u);             /* 0x004FF4 */
    wr32(m, a5 + 0x1CEAu, 0x00608310u);             /* 0x004FFC */
    wr32(m, a5 + 0x1CD6u, 0u);                      /* 0x005004 */
    wr32(m, a5 + 0x1CDAu, 0u);                      /* 0x005008 */
    wr16(m, a5 + 0x1CDEu, rd16(m, a5 + 0x1CDEu) & 0xFFEDu);  /* 0x00500C */
}

/* 0x00508A: rotate the sprite record at the A5+0x1CE2 cursor. */
static void h_508A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t s_d0 = r->d[0], s_a0 = r->a[0], s_a1 = r->a[1];
    uint32_t a0, a1, d0;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1CE4u));  /* 0x00508A */
    d0 = (uint16_t)r->d[0] & 0x7FF0u;                    /* 0x00508E andi.w */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    if (d0 > 0x3FF0u) {                                  /* 0x005096 bls.w */
        wr16(m, a5 + 0x1CE4u, (uint16_t)(rd16(m, a5 + 0x1CE4u) & 0x8000u));
        wr16(m, a5 + 0x1CE4u, (uint16_t)(rd16(m, a5 + 0x1CE4u) | 0x3FF0u));
    }
    /* 0x0050A6 bfextu $1ce2(a5){16:1},d0 : bit 16 = MSB of the byte at +0x1CE4 */
    d0 = (uint32_t)((rd8(m, a5 + 0x1CE4u) & 0x80u) != 0u);
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    a0 = a5 + 0x1CE6u + d0 * 4u;                        /* 0x0050AC lea.l */
    a1 = rd32(m, a0);                                   /* 0x0050B2 */
    wr16(m, a1 + 0xCu, 0u);                             /* 0x0050B4 clr.w */
    a1 = rd32(m, a5 + 0x1CE2u);                         /* 0x0050B8 */
    wr32(m, a0, a1);                                    /* 0x0050BC */
    wr16(m, a1, 0u);                                    /* 0x0050BE */
    d0 = (uint16_t)((d0 >> 5) | (d0 << 11));            /* 0x0050C0 ror.w #$5 */
    d0 = (uint16_t)(d0 | 0x83FFu);                      /* 0x0050C2 ori.w */
    wr16(m, a1 + 0xCu, (uint16_t)d0);                   /* 0x0050C6 */
    d0 = rd32(m, a5 + 0x1CE2u);                         /* 0x0050CA */
    d0 &= 0xFFFF8000u;                                  /* 0x0050CE */
    d0 |= 0x3FF0u;                                      /* 0x0050D4 ori.w */
    a1 = d0;                                            /* 0x0050D8 movea.l d0,a1 */
    wr16(m, a1, 0u);                                    /* 0x0050DA */
    d0 = (uint16_t)(d0 >> 4);                           /* 0x0050DC lsr.w #$4 */
    d0 = (uint16_t)(d0 | 0x8000u);                      /* 0x0050DE */
    wr16(m, a1 + 0xCu, (uint16_t)d0);                   /* 0x0050E2 */
    r->d[0] = s_d0;                                     /* movem.l (a7)+ */
    r->a[0] = s_a0;
    r->a[1] = s_a1;
}

/* 0x004E38: programme the two F3 sprite banks and the scroll registers. */
static void h_004E38(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t s_d0 = r->d[0], s_a0 = r->a[0], s_a1 = r->a[1];
    uint32_t a0, a1, d0;

    push_long(m, r, 0x004E40u);                     /* 0x004E3C bsr.w $4f82 */
    h_004F82(m, r);
    a0 = 0x600000u;                                 /* 0x004E40 */
    a1 = 0x600010u;                                 /* 0x004E46 */
    wr16(m, a0 + 2u, 0xFFFFu);                      /* 0x004E4C */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                 /* 0x004E52 */
    wr16(m, a0 + 6u, 0x8000u);                      /* 0x004E5C */
    wr16(m, a0 + 0x8006u, 0x8000u);                 /* 0x004E62 */
    wr16(m, a1 + 2u, 0xFFFFu);                      /* 0x004E6C */
    wr16(m, a1 + 0x8002u, 0xFFFFu);                 /* 0x004E72 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7EC2u));  /* 0x004E7C */
    d0 = (uint16_t)((uint16_t)r->d[0] & 1u);             /* 0x004E80 andi.w */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    if (d0 == 0u) {                                      /* 0x004E84 bne */
        wr16(m, a1 + 4u, 0xA02Eu);                      /* 0x004E86 */
        wr16(m, a1 + 0x8004u, 0xA02Eu);                 /* 0x004E8C */
        wr16(m, a1 + 6u, 0x0018u);                      /* 0x004E96 */
        wr16(m, a1 + 0x8006u, 0x0018u);                 /* 0x004E9C */
    } else {
        wr16(m, a1 + 4u, 0xA092u);                      /* 0x004EA8 */
        wr16(m, a1 + 0x8004u, 0xA092u);                 /* 0x004EAE */
        wr16(m, a1 + 6u, 0u);                           /* 0x004EB8 */
        wr16(m, a1 + 0x8006u, 0u);                      /* 0x004EBE */
    }
    d0 = (uint16_t)((d0 >> 3) | (d0 << 13));            /* 0x004EC8 ror.w #$3 */
    d0 = (uint16_t)(d0 | 0x0100u);                      /* 0x004ECA ori.w */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    wr16(m, a0 + 0xAu, (uint16_t)d0);                   /* 0x004ECE */
    wr16(m, a0 + 0x800Au, (uint16_t)d0);                /* 0x004ED2 */
    wr16(m, a5 + 0x1CDEu, (uint16_t)d0);                /* 0x004EDA */
    a0 = 0x600020u;                                     /* 0x004EDE */
    wr16(m, a0 + 2u, 0xFFFFu);                          /* 0x004EE4 */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                     /* 0x004EEA */
    wr16(m, a0 + 4u, 0x5000u);                          /* 0x004EF4 */
    wr16(m, a0 + 0x8004u, 0x5000u);                     /* 0x004EFA */
    a0 = 0x603FF0u;                                     /* 0x004F04 */
    wr16(m, a0, 0u);                                    /* 0x004F0A */
    wr16(m, a0 + 0x8000u, 0u);                          /* 0x004F0E */
    wr16(m, a0 + 4u, 0u);                               /* 0x004F18 */
    wr16(m, a0 + 0x8004u, 0u);                          /* 0x004F1E */
    wr16(m, a0 + 6u, 0u);                               /* 0x004F28 */
    wr16(m, a0 + 0x8006u, 0u);                          /* 0x004F2E */
    wr16(m, a0 + 8u, 0u);                               /* 0x004F38 */
    wr16(m, a0 + 0x8008u, 0u);                          /* 0x004F3E */
    wr16(m, a0 + 0xAu, 0u);                             /* 0x004F48 */
    wr16(m, a0 + 0x800Au, 0u);                          /* 0x004F4E */
    wr16(m, a0 + 0xCu, 0x83FFu);                        /* 0x004F58 */
    wr16(m, a0 + 0x800Cu, 0x8BFFu);                     /* 0x004F5E */
    wr16(m, a0 + 0xEu, 0u);                             /* 0x004F68 */
    wr16(m, a0 + 0x800Eu, 0u);                          /* 0x004F6E */
    push_long(m, r, 0x004F7Cu);                         /* 0x004F78 bsr.w $508a */
    h_508A(m, r);
    r->d[0] = s_d0;                                     /* 0x004F7C movem.l (a7)+ */
    r->a[0] = s_a0;
    r->a[1] = s_a1;
}

/* 0x0034A0: release a note whose instrument byte matches. */
static void h_0034A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, d0;

    d0 = (uint16_t)rd16(m, sp + 4u);                /* 0x0034A4 $18(a7) after movem */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x0034A8 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4));  /* 0x0034AC */
    a0 += 1u;                                       /* 0x0034B0 adda.w #$1 */
    d0 = (uint32_t)rd8(m, a0);                      /* 0x0034B6 */
    d0 = (uint32_t)(uint16_t)((uint16_t)d0 - 1u);   /* 0x0034B8 subi.w #$1 */
    d0 = (uint32_t)(uint16_t)((uint16_t)d0 << 3);   /* 0x0034BC asl.w #$3 */
    d0 = (uint32_t)(uint16_t)((uint16_t)d0 + rd8(m, a0 + 2u));  /* 0x0034BE add.b */
    d0 = (uint32_t)rd8(m, a5 + 0x9E8Fu + (uint32_t)(int32_t)(int16_t)d0);  /* 0x0034C2 */
    if (d0 == 0u)                                   /* 0x0034C8 beq */
        return;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))             /* 0x0034CA bne */
        return;
    {
        uint32_t a1 = 0xC00000u;                    /* 0x0034D0 */
        uint32_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);  /* 0x0034D6 */
        uint32_t a2 = a5 - 0x7E2Cu;                 /* 0x0034DC */
        wr16(m, a2, 0x058Bu);                       /* 0x0034E0 */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                     /* 0x0034E4 */
        a2++;
        wr8(m, a2, rd8(m, a0 + 2u));                /* 0x0034E6 */
        a2++;
        wr8(m, a2, rd8(m, sp + 6u));                /* 0x0034EA $1b(a7) */
        r->a[1] = a1;
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->a[2] = a2;
        push_long(m, r, 0x0034F2u);                 /* 0x0034EE bsr $2e8c */
        (void)Ea_002E8C(m, r);
        d1 = (uint16_t)((uint16_t)r->d[1] * 2u);    /* 0x0034F2 add.w d1,d1 */
        wr16(m, 0xC00480u, (uint16_t)d1);           /* 0x0034F4 */
    }
}

/* 0x14FD1A: publish the hit record into the A5+0x4DEC..0x4DF0 slots. */
static void h_14FD1A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint16_t d0 = rd16(m, sp + 4u);                 /* 0x14FD1E $14(a7) */
    uint16_t d1 = rd16(m, sp + 6u);                 /* 0x14FD22 */

    wr16(m, a5 + 0x4DEEu, rd16(m, sp + 8u));        /* 0x14FD26 */
    wr16(m, a5 + 0x4DECu, rd16(m, sp + 0x0Au));     /* 0x14FD2C */
    wr32(m, a5 + 0x4DF0u, rd32(m, sp + 0x0Cu));     /* 0x14FD32 */
    wr16(m, a5 - 0x60C6u, d0);                      /* 0x14FD38 */
    wr16(m, a5 - 0x60C4u, d1);                      /* 0x14FD3C */
    wr16(m, a5 - 0x60C2u, 0x0118u);                 /* 0x14FD40 */
    push_long(m, r, 0x14FD4Cu);                     /* 0x14FD46 jsr $393c */
    (void)Ea_00393C(m, r);
}

/* 0x14FD52: give the object at the stack argument a free A5+0x4DCA slot. */
static void h_14FD52(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, r->a[7] + 4u);            /* 0x14FD52 movea.l $4(a7),a0 */
    uint32_t a1 = a5 + 0x4DCAu;                     /* 0x14FD56 lea.l */
    uint32_t d3 = 7u;                               /* 0x14FD5A moveq #$7,d3 */
    uint32_t d0;

    r->a[0] = a0;                                   /* 0x14FD52 movea.l */
    for (;;) {
        if (rd32(m, a1) != 0u) {                    /* 0x14FD5E beq.w */
            uint32_t a4 = rd32(m, a1);              /* 0x14FD64 */
            r->a[0] = a0;
            r->a[4] = a4;
            r->d[0] = 0u;                           /* 0x14FD66 moveq #$0,d0 */
            push_long(m, r, 0x14FD6Cu);             /* 0x14FD68 bsr $150172 */
            (void)Ea_150172(m, r);
            d0 = (uint16_t)r->d[0];
            if (d0 != 0u) {                         /* 0x14FD6C beq.w */
                wr32(m, a4 + 0xD4u, a0);            /* 0x14FD72 */
                wr16(m, a4 + 0x56u, 0u);            /* 0x14FD76 */
                wr32(m, a1, 0u);                    /* 0x14FD7C */
                r->d[0] = set_word(r->d[0], (uint16_t)d0);
                return;                             /* 0x14FD8E rts */
            }
        }
        a1 += 4u;                                   /* 0x14FD84 */
        d3 = (uint16_t)(d3 - 1u);                   /* 0x14FD88 dbra */
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                   /* 0x14FD8C moveq #$0,d0 */
}

/* 0x003706: refresh the A5-0x7E18 ramp byte from the A5-0x7F2A rate and the
 * A5-0x7E1A counter (signed interpolation, rounded by ASR #8). */
static void h_3706(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    int16_t d0 = (int16_t)rd16(m, a5 - 0x7F2Au);    /* 0x00370C */
    int16_t rate = (int16_t)rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {              /* 0x003710 beq */
        d0 = (int16_t)(d0 - 0x20);
        if (d0 >= 0)                                 /* 0x00371A bge */
            goto L_DONE;
        d0 = (int16_t)((int32_t)d0 * rate);          /* 0x00371C muls.w */
        d0 = (int16_t)(d0 >> 8);                     /* 0x003720 asr.w #$8 */
        d0 = (int16_t)(d0 + rate);                   /* 0x003722 */
    } else {
        d0 = (int16_t)(d0 - 0x20);
        if (d0 <= 0)                                 /* 0x00372C ble */
            goto L_DONE;
        d0 = (int16_t)((int32_t)d0 * rate);          /* 0x00372E */
        d0 = (int16_t)(d0 >> 8);                     /* 0x003732 */
        d0 = (int16_t)(0u - (uint16_t)d0);           /* 0x003734 neg.w */
        d0 = (int16_t)(d0 + rate);                   /* 0x003736 */
    }
L_DONE:
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x7Fu));    /* 0x003740 andi.b/0x003744 */
}

/* 0x002E8C is already translated: queue the A5-0x7E2C block to A1+D1. */
static void h_q2E8C(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    (void)Ea_002E8C(m, r);
}

/* Append "<id> <byte>" (the 0x381 queue header) at A5-0x7E2C. */
static uint32_t h_hdr(const f3mem_t *m, uint32_t a5, uint16_t hdr, uint8_t b0)
{
    uint32_t a2 = a5 - 0x7E2Cu;

    wr16(m, a2, hdr);
    a2 += 2u;
    wr8(m, a2, b0);
    return a2 + 1u;
}

/* 0x002F8E: "play note" command. */
static void h_2F8E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    const uint8_t cmd = rd8(m, a0);
    uint32_t d0 = cmd;

    if (d0 & 0x80u) {                               /* 0x002F92 bmi */
        uint8_t d2;
        d0 &= 0x7Fu;                                /* 0x002FD0 andi.b #$7f */
        wr8(m, a5 - 0x7EACu + d0, cmd);             /* 0x002FD8 */
        d2 = (uint8_t)d0;                           /* 0x002FDC move.b d0,d2 */
        (void)h_hdr(m, a5, 0x0381u, cmd);           /* 0x002FE2 */
        h_q2E8C(m, r, 0x002FECu);                   /* 0x002FE8 bsr $2e8c */
        wr16(m, a5 - 0x7E1Cu, 0u);                  /* 0x002FEC */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x002FF0 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));      /* 0x002FF4 */
        h_3706(m, r);                               /* 0x002FFA bsr $3706 */
        (void)h_hdr(m, a5, 0x0486u, cmd);           /* 0x002FFE */
        {   /* the second header byte is the ramp byte */
            uint32_t a2 = a5 - 0x7E2Cu + 3u;
            wr8(m, a2, rd8(m, a5 - 0x7E18u));
        }
        h_q2E8C(m, r, 0x003010u);                   /* 0x00300C bsr $2e8c */
        (void)h_hdr(m, a5, 0x0486u, cmd);           /* 0x003010 */
        wr8(m, a5 - 0x7E2Cu + 3u, d2);              /* 0x003018 move.b d2 */
        wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a5 - 0x7E18u));  /* 0x00301A */
        h_q2E8C(m, r, 0x003022u);                   /* 0x00301E bsr $2e8c */
        return;
    }
    wr8(m, a5 - 0x7EACu + d0, cmd);                 /* 0x002F98 */
    (void)h_hdr(m, a5, 0x0381u, cmd);               /* 0x002FA0 */
    h_q2E8C(m, r, 0x002FAAu);                       /* 0x002FA6 bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0u);                      /* 0x002FAA */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x002FAE */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x002FB2 */
    h_3706(m, r);                                   /* 0x002FB8 bsr $3706 */
    (void)h_hdr(m, a5, 0x0486u, cmd);               /* 0x002FBC */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a5 - 0x7E18u));  /* 0x002FC6 */
    h_q2E8C(m, r, 0x002FCEu);                       /* 0x002FCA bsr $2e8c */
}

/* 0x003024: "set instrument" command. */
static void h_3024(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    const uint8_t cmd = rd8(m, a0);
    const uint32_t d0 = (uint32_t)cmd & 0x7Fu;

    wr8(m, a5 - 0x7EACu + d0, cmd);                 /* 0x003030 */
    (void)h_hdr(m, a5, 0x0381u, cmd);               /* 0x003038 */
    h_q2E8C(m, r, 0x003042u);                       /* 0x00303E bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0u);                      /* 0x003042 */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x003046 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x00304A */
    h_3706(m, r);                                   /* 0x003050 bsr $3706 */
    (void)h_hdr(m, a5, 0x0486u, cmd);               /* 0x003054 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a5 - 0x7E18u));  /* 0x00305E */
    h_q2E8C(m, r, 0x003066u);                       /* 0x003062 bsr $2e8c */
    (void)h_hdr(m, a5, 0x0488u, cmd);               /* 0x003066 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x003070 */
    h_q2E8C(m, r, 0x003078u);                       /* 0x003074 bsr $2e8c */
}

/* 0x00307A: "set volume/envelope" command. */
static void h_307A(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t p1, p2;
    uint16_t d0;

    d0 = (uint16_t)rd8(m, a0);                      /* 0x00307C move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                       /* 0x00307E subi.w #$1 */
    d0 = (uint16_t)(d0 << 3);                       /* 0x003082 asl.w #$3 */
    d0 = (uint16_t)(d0 + (uint16_t)rd8(m, a0 + 2u));/* 0x003084 add.b */
    /* 0x003088 pea.l $9eae(a5,d0.w*2) ; 0x00308E pea.l $9e8f(a5,d0.w) */
    p1 = a5 + 0x9EAEu + (uint32_t)((int32_t)(int16_t)d0 * 2);
    p2 = a5 + 0x9E8Fu + (uint32_t)(int32_t)(int16_t)d0;
    if (rd16(m, p1) == 0u)                          /* 0x003094 beq */
        goto L_0030B8;
    {
        uint16_t v = (uint16_t)(uint32_t)rd8(m, p2);    /* 0x00309C */
        if (v == 0u)
            goto L_0030B8;
        (void)h_hdr(m, a5, 0x058Fu, rd8(m, a0));    /* 0x0030A4 */
        wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u)); /* 0x0030AE */
        wr8(m, a5 - 0x7E2Cu + 4u, (uint8_t)v);      /* 0x0030B2 */
        h_q2E8C(m, r, 0x0030B8u);                   /* 0x0030B4 bsr $2e8c */
    }
L_0030B8:
    (void)h_hdr(m, a5, 0x068Du, rd8(m, a0));        /* 0x0030B8 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x0030C2 */
    wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a0 + 3u));     /* 0x0030C6 */
    wr8(m, a5 - 0x7E2Cu + 5u, rd8(m, a0 + 4u));     /* 0x0030CA */
    h_q2E8C(m, r, 0x0030D2u);                       /* 0x0030CE bsr $2e8c */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                 /* 0x0030D2 */
    wr16(m, a5 - 0x7E1Au, 0u);                      /* 0x0030D8 */
    wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));          /* 0x0030DC */
    h_3706(m, r);                                   /* 0x0030E2 bsr $3706 */
    (void)h_hdr(m, a5, 0x068Eu, rd8(m, a0));        /* 0x0030E6 */
    wr8(m, a5 - 0x7E2Cu + 3u, rd8(m, a0 + 2u));     /* 0x0030F0 */
    wr8(m, a5 - 0x7E2Cu + 4u, rd8(m, a0 + 5u));     /* 0x0030F4 */
    wr8(m, a5 - 0x7E2Cu + 5u, rd8(m, a5 - 0x7E18u));/* 0x0030F8 */
    h_q2E8C(m, r, 0x003100u);                       /* 0x0030FC bsr $2e8c */
    /* 0x003100 movea.l (a7)+,a2 ; move.b $5(a0),(a2) */
    wr8(m, p2, rd8(m, a0 + 5u));
    /* 0x003106 movea.l (a7)+,a2 ; ... move.w d0,(a2) */
    {
        int16_t v = (int16_t)(uint32_t)rd8(m, a0 + 6u);  /* 0x003108 moveq #0 */
        if (v < 0)                                   /* 0x003110 bmi */
            goto L_00311A;
        if (v == 0)                                  /* 0x003112 bne */
            v = 1;                                   /* 0x003114 moveq #$1 */
        v = (int16_t)((int32_t)v * 0x3C);            /* 0x003116 muls.w */
L_00311A:
        wr16(m, p1, (uint16_t)v);                    /* 0x00311A move.w d0,(a2) */
    }
}

/* 0x00311E: raw byte stream into the DPRAM ring at A1+D1. */
static void h_311E(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint16_t d0 = (uint16_t)(uint32_t)rd8(m, a0);   /* 0x003120 move.b (a0)+,d0 */
    uint32_t d1 = (uint16_t)r->d[1];
    uint32_t p = a0 + 1u;

    do {
        wr8(m, r->a[1] + (d1 & 0x3FFu), rd8(m, p)); /* 0x003124 */
        p++;
        d1 = (d1 + 1u) & 0x3FFu;                    /* 0x003128/0x00312A */
        d0--;
    } while (d0 != 0xFFFFu);                        /* 0x00312E dbra */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;
}

/* 0x002F3A: dispatch sound command D0.w (word arg on the stack) through the
 * ROM byte table at (A5-0x7EB4)+id*4 and the 0x2F84 offset table; the DPRAM
 * write index at 0xC00480 is advanced by the handlers. */
static void h_2F3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t entry_sp = r->a[7];
    const uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    const uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t arg, ptr, cmd;

    r->a[7] = entry_sp - 24u;                       /* 0x002F3A movem.l d0-d2/a0-a2 */
    arg = (uint32_t)rd16(m, entry_sp + 2u);         /* 0x002F44 move.w $1c(a7),d0 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                 /* 0x002F3E bne */
        goto L_2F7E;
    if ((int16_t)arg < 0)                           /* 0x002F48 bmi */
        goto L_2F7E;
    if ((int16_t)arg > (int16_t)rd16(m, 0x008334u)) /* 0x002F4A/0x002F50 bgt */
        goto L_2F7E;
    r->a[1] = 0xC00000u;                            /* 0x002F54 lea.l */
    r->d[1] = set_word(r->d[1],                  /* 0x002F5A move.w $480(a1),d1 */
                       (uint16_t)(rd16(m, 0xC00480u) >> 1));
    ptr = rd32(m, a5 - 0x7EB4u);                    /* 0x002F60 movea.l */
    ptr = rd32(m, ptr + arg * 4u);                  /* 0x002F64 movea.l (a0,d0.w*4) */
    r->a[0] = ptr;
    cmd = (uint32_t)rd8(m, ptr);                    /* 0x002F68 moveq #0 ; move.b (a0)+,d0 */
    r->a[0] = ptr + 1u;
    /* 0x002F6C move.w $2f84(pc,d0.w*2),d0 */
    cmd = (uint16_t)rd16(m, 0x2F84u + (uint32_t)((int32_t)(int16_t)cmd * 2));
    r->d[0] = set_word(r->d[0], (uint16_t)cmd);
    switch (0x2F84u + (uint32_t)(int32_t)(int16_t)cmd) {
    case 0x002F8Eu: h_2F8E(m, r, r->a[0]); break;   /* 0x002F74 jsr $2f84(pc,d0.w) */
    case 0x003024u: h_3024(m, r, r->a[0]); break;
    case 0x00307Au: h_307A(m, r, r->a[0]); break;
    case 0x00311Eu: h_311E(m, r, r->a[0]); break;
    case 0x003134u: break;                          /* 0x003134 rts */
    default: break;                                 /* no such table entry */
    }
    /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] * 2u));
    wr16(m, 0xC00480u, (uint16_t)r->d[1]);

L_2F7E:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = entry_sp;                             /* 0x002F82 rts */
    r->a[7] += 4u;
}


static int ea_0c322a_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    r->d[5] = set_word(r->d[5], (uint16_t)rd8(m, r->a[6]));  /* 0x0C322A move.b (a6)+,d5 */
    r->a[6] += 1u;
    push_long(m, r, 0x0C3232u);                     /* 0x0C322C jsr $c18f2 */
    (void)Ea_0C18F2(m, r);
    push_long(m, r, 0x0C3238u);                     /* 0x0C3232 jsr $c00a2 */
    (void)Ea_0C00A2(m, r);
    push_long(m, r, 0x0C323Eu);                     /* 0x0C3238 jsr $c1a8c */
    h_C1A8C(m, r);
    push_long(m, r, 0x0C3244u);                     /* 0x0C323E jsr $c05a2 */
    (void)Ea_0C05A2(m, r);
    push_long(m, r, 0x0C324Au);                     /* 0x0C3244 jsr $c03cc */
    h_C03CC(m, r);
    push_long(m, r, 0x0C3250u);                     /* 0x0C324A jsr $bfb20 */
    if (h_BFB20(m, r) < 0)
        return -1;
    push_long(m, r, 0x0C3256u);                     /* 0x0C3250 jsr $bfa96 */
    (void)Ea_0BFA96(m, r);
    push_long(m, r, 0x0C325Cu);                     /* 0x0C3256 jsr $c0196 */
    h_C0196(m, r);
    if (rd16(m, a4 + 0x848u) == 0u) {               /* 0x0C325C bne */
        push_long(m, r, 0x0C3268u);                 /* 0x0C3262 jsr $c07d6 */
        (void)Ea_0C07D6(m, r);
        push_long(m, r, 0x0C326Eu);                 /* 0x0C3268 jsr $c177a */
        (void)Ea_0C177A(m, r);
        push_long(m, r, 0x0C3274u);                 /* 0x0C326E jsr $c0e92 */
        (void)Ea_0C0E92(m, r);
    }
    push_long(m, r, 0x0C327Au);                     /* 0x0C3274 jsr $c3d90 */
    (void)h_C3D90(m, r);
    push_long(m, r, 0x0C3280u);                     /* 0x0C327A jsr $c2062 */
    (void)Ea_0C2062(m, r);
    if (rd16(m, a5 + 0x1BEEu) != 0u)                /* 0x0C3280 bne */
        goto L_C32C8;
    push_long(m, r, 0x0C328Cu);                     /* 0x0C3286 jsr $c216e */
    (void)Ea_0C216E(m, r);
    if ((uint16_t)r->d[2] == 0u)                    /* 0x0C328C beq */
        goto L_C32A8;
    push_long(m, r, 0x0C3294u);                     /* 0x0C328E jsr $c2216 */
    h_C2216(m, r, 0xC21ECu);
    wr32(m, a4 + 0x52u, 0u);                        /* 0x0C3294 clr.l */
    push_long(m, r, 0x0C329Cu);                     /* 0x0C3298 bsr.w $c38f0 */
    h_C38F0(m, r);
    /* 0x0C329C movea.l ([$72,a4],$4),a0 ; 0x0C32A4 jmp (a0) -- the state's
     * own step routine: not a translated target here. */
    r->a[0] = rd32(m, rd32(m, a4 + 0x72u) + 4u);
    r->a[7] = sp + 4u;
    return 0;

L_C32A8:
    push_long(m, r, 0x0C32AEu);                     /* 0x0C32A8 jsr $c20d6 */
    (void)h_C20D6(m, r);
    if ((uint16_t)r->d[2] == 0u)                    /* 0x0C32AE beq */
        goto L_C32C8;
    push_long(m, r, 0x0C32B6u);                     /* 0x0C32B0 jsr $c2204 */
    h_C2216(m, r, 0xC21F8u);
    wr32(m, a4 + 0x52u, 0u);                        /* 0x0C32B6 clr.l */
    push_long(m, r, 0x0C32BEu);                     /* 0x0C32BA bsr.w $c38f0 */
    h_C38F0(m, r);
    r->a[0] = rd32(m, rd32(m, a4 + 0x72u) + 4u);    /* 0x0C32BE jmp (a0) */
    r->a[7] = sp + 4u;
    return 0;

L_C32C8:
    push_long(m, r, 0x0C32CEu);                     /* 0x0C32C8 jsr $c2416 */
    h_C2416(m, r);
    push_long(m, r, 0x0C32D4u);                     /* 0x0C32CE jsr $c2706 */
    h_C2706(m, r);
    /* 0x0C32D4 jmp $c24d4.l (no return address of our own: it pops ours) */
    (void)Ea_0C24D4(m, r);
    return 0;
}

/* 0x0C322A leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C322A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c322a_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
