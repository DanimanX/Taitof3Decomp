/* ROM 0x04534A: draw the HUD text layer (tilemap 0x610000): outside the
 * game modes (A5-0x326B < 2) or with the HUD off (A5+0x1FA) hide the three
 * HUD sprites (bit 7 of A5-0x70D8/-0x70B8/-0x7098) and clear the first 0x50
 * bytes of the layer. Otherwise per player: "game over"/continue text
 * (A5-0x3263 and A5-0x3294/-0x3293), the score through 0x00606A with the
 * life icon (table 0x0455D8 by lives, capped at 9; blank glyph 0x065860
 * for a zero score) in 2-player mode, or the blinking "push start" /
 * "insert coin" text picked by 0x045600 / 0x04567E on bit 6 of A5-0x7FFD;
 * then the hi-score (0x00606A case 0) and its label. Text blocks go
 * through 0x01B434. */
#include "bb_auto.h"

static void push32(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }
static void push16(const f3mem_t *m, f3regs_t *r, uint16_t v) { r->a[7] -= 2u; wr16(m, r->a[7], v); }

/* ROM 0x01B434: copy a text block (src: width-1, height-1, then tile words)
 * to the tilemap at dest (SP+4) with attribute word SP+8 (+0x400); rows are
 * 0x100 apart, written by 0x01B48C, or mirrored by 0x01B496 when attribute
 * bit 14 is set. A NULL src clears 0x2000 bytes from dest instead.
 * d0-d3/a0-a3 are saved and restored. */
void Bb_01B434_copy(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[8] = { r->d[0], r->d[1], r->d[2], r->d[3], r->a[0], r->a[1], r->a[2], r->a[3] };
    uint32_t sp, a0, a1, a3;
    uint16_t d1, d2;
    int i;

    r->a[7] -= 32u;                             /* 0x01B434 movem.l d0-d3/a0-a3,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 8; i++)
        wr32(m, sp + 4u * (uint32_t)i, sv[i]);
    a1 = rd32(m, sp + 0x24u);                   /* 0x01B438 */
    a0 = rd32(m, sp + 0x2Au);                   /* 0x01B43C */
    if (a0 == 0u) {                             /* 0x01B440 cmpa.l #0,a0 ; beq */
        for (i = 0; i < 0x800; i++)             /* 0x01B47A-0x01B482 */
            wr32(m, a1 + 4u * (uint32_t)i, 0u);
    } else {
        d1 = rd8(m, a0);                        /* 0x01B448 moveq ; move.b (a0)+,d1 */
        d2 = rd8(m, a0 + 1u);                   /* 0x01B44C */
        r->a[0] = a0 + 2u;
        r->d[0] = (sv[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, sp + 0x28u) + 0x0400u); /* 0x01B450 ; 0x01B454 */
        r->d[1] = d1;
        r->d[2] = d2;
        a3 = 0x0001B48Cu;                       /* 0x01B458 */
        if (r->d[0] & 0x4000u) {                /* 0x01B45C btst #14,d0 */
            a3 = 0x0001B496u;                   /* 0x01B462 */
            a1 = a1 + 4u + (uint32_t)((int32_t)(int16_t)d1 * 4); /* 0x01B466 lea 4(a1,d1.w*4),a1 */
        }
        for (;;) {
            r->a[2] = a1;                       /* 0x01B46A */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | d1; /* 0x01B46C */
            push32(m, r, 0x0001B470u);          /* 0x01B46E jsr (a3) */
            if (a3 == 0x0001B48Cu)
                Bb_01B48C(m, r);
            else
                Bb_01B496(m, r);
            a1 += 0x100u;                       /* 0x01B470 */
            d2 = (uint16_t)(d2 - 1u);           /* 0x01B474 dbra d2 */
            if (d2 == 0xFFFFu)
                break;
        }
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->a[0] = sv[4]; r->a[1] = sv[5]; r->a[2] = sv[6]; r->a[3] = sv[7];
    r->a[7] = sp + 32u + 4u;                    /* 0x01B486 movem.l (a7)+ ; 0x01B48A rts */
}

/* ROM 0x045600: blink phase 0 text for player D2.b: A0 = text pointer from
 * the table at 0x0456A0 (coin/credit state A5-0x7DDE, A5-0x7DA4, A5-0x7DA6,
 * A5-0x7DD4; ROM word 0xFFFFE = 2 is the multi-credit setting). */
static void h_045600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], t = 0x000456A0u;
    uint8_t d2 = (uint8_t)r->d[2];
    uint32_t a0;

    if (d2 == 1u) {                             /* 0x045604 */
        a0 = rd32(m, t + 0x24u);
    } else if (rd16(m, 0x000FFFFEu) != 2u) {    /* 0x045610 */
        if (rd16(m, a5 - 0x7DDEu) != 0u)
            a0 = rd32(m, t);                    /* 0x045620 */
        else if (rd16(m, a5 - 0x7DA4u) == 1u)
            a0 = rd32(m, t + 4u);               /* 0x04562E */
        else
            a0 = rd32(m, t + 0x14u);            /* 0x045634 */
    } else {
        uint16_t d0, d1;

        if (d2 != 3u) {                         /* 0x04563A */
            d0 = rd16(m, a5 - 0x7DA4u);         /* 0x045640 */
            d1 = rd16(m, a5 - 0x7DD4u);         /* 0x045644 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if (rd16(m, a5 - 0x7DDEu) != 0u) {  /* 0x045648 */
                a0 = rd32(m, t);
                goto done;
            }
        } else {
            if (rd16(m, a5 - 0x7DDEu) != 0u) {  /* 0x045666 tst.w ; bne 0x045678 */
                a0 = rd32(m, t);
                goto done;
            }
            d0 = rd16(m, a5 - 0x7DA6u);         /* 0x04566C */
            d1 = rd16(m, a5 - 0x7DD4u);         /* 0x045670 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if ((int16_t)d0 <= (int16_t)d1) {   /* 0x045674 cmp.w d1,d0 ; bgt */
                a0 = rd32(m, t);                /* 0x045678 */
                goto done;
            }
        }
        if (d1 == 0u) {                         /* 0x045654 tst.w d1 ; bne */
            a0 = rd32(m, t + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x045658 */
        } else {
            d0 = (uint16_t)(d0 - d1);           /* 0x04565E sub.w d1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            a0 = rd32(m, t + 0x14u + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x045660 */
        }
    }
done:
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x04567C rts */
}

/* ROM 0x04567E: blink phase 1 text: A0 = *(0x0456C8 + (D2.b == 3 ? 4 : 0)). */
static void h_04567E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, 0x000456C8u + ((uint8_t)r->d[2] == 3u ? 4u : 0u)); /* 0x04567E-0x04568E */
    r->a[7] += 4u;                              /* 0x045692 bra ; 0x045696 rts */
}

static void block(const f3mem_t *m, f3regs_t *r, uint32_t dest, uint16_t attr, uint32_t src, uint32_t ret)
{
    push32(m, r, src);                          /* move.l #src,-(a7) / pea (a0) */
    push16(m, r, attr);                         /* move.w #attr,-(a7) */
    push32(m, r, dest);                         /* move.l #dest,-(a7) */
    push32(m, r, ret);                          /* jsr 0x01B434 */
    Bb_01B434_copy(m, r);
    r->a[7] += 10u;                             /* adda.w #$a,a7 */
}

static void score(const f3mem_t *m, f3regs_t *r, uint32_t val, uint16_t sel, uint32_t ret)
{
    push32(m, r, val);                          /* move.l $2xx(a5),-(a7) */
    push16(m, r, sel);                          /* move.w #sel,-(a7) */
    push32(m, r, ret);                          /* jsr 0x00606A */
    Bb_00606A(m, r);
    r->a[7] += 6u;                              /* adda.w #6,a7 */
}

/* life icon for the lives word at A5+off (capped at 9), blank for a zero score */
static void lives(const f3mem_t *m, f3regs_t *r, uint32_t lv, uint32_t icon, uint32_t sc, uint32_t blank)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + lv);

    if (!((uint16_t)(d0 - 9u) & 0x8000u))       /* cmpi.w #9,d0 ; bmi */
        d0 = 9u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr32(m, a5 - icon, rd32(m, 0x000455D8u + (uint32_t)d0 * 4u)); /* move.l $455d8(pc,d0.w*4) */
    if (rd32(m, a5 + sc) == 0u)                 /* tst.l ; bne */
        wr32(m, a5 - blank, 0x00065860u);
}

static void blink(const f3mem_t *m, f3regs_t *r, uint8_t player, uint32_t ret)
{
    r->d[7] = (rd8(m, r->a[5] - 0x7FFDu) >> 6) & 1u; /* bfextu -$8000(a5){25:1},d7 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | player; /* move.b -$3280/-$327f(a5),d2 */
    push32(m, r, ret);                          /* jsr ([$45698,pc,d7.w*4]) */
    if (r->d[7] == 0u)
        h_045600(m, r);
    else
        h_04567E(m, r);
}

static void bclr7(const f3mem_t *m, uint32_t a) { wr8(m, a, (uint8_t)(rd8(m, a) & 0x7Fu)); }

int Bb_04534A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int i;

    if (((uint8_t)(rd8(m, a5 - 0x326Bu) - 2u) & 0x80u) || rd8(m, a5 + 0x1FAu) == 0u) { /* 0x04534A bpl ; 0x0453E6 */
        bclr7(m, a5 - 0x70D8u);                 /* 0x045354 */
        bclr7(m, a5 - 0x70B8u);
        bclr7(m, a5 - 0x7098u);
        for (i = 0; i < 20; i++)                /* 0x045366-0x0453DE */
            wr32(m, 0x00610000u + 4u * (uint32_t)i, 0u);
        r->a[0] = 0x00610050u;
        r->a[7] += 4u;                          /* 0x0453E4 rts */
        return 0;
    }
    /* player 1 */
    if (rd8(m, a5 - 0x3263u) != 0u && rd8(m, a5 - 0x3294u) != 0u) { /* 0x0453EE / 0x0453F4 */
        bclr7(m, a5 - 0x70D8u);                 /* 0x0453FA */
        block(m, r, 0x00610000u, 0x011Eu, 0x00084C0Eu, 0x00045416u);
    } else if (rd8(m, a5 - 0x326Bu) == 2u && rd8(m, a5 - 0x3280u) == 2u) { /* 0x04541E / 0x045426 */
        score(m, r, rd32(m, a5 + 0x230u), 1u, 0x0004543Cu); /* 0x04542E-0x04543C */
        lives(m, r, 0x242u, 0x318Au, 0x230u, 0x3194u); /* 0x045440-0x04545C */
        wr8(m, a5 - 0x70D8u, 0x84u);            /* 0x045464 */
        block(m, r, 0x00610000u, 0x011Eu, 0x00084A82u, 0x00045480u);
    } else {
        bclr7(m, a5 - 0x70D8u);                 /* 0x045486 */
        blink(m, r, rd8(m, a5 - 0x3280u), 0x0004549Cu); /* 0x04548C-0x045496 */
        block(m, r, 0x00610000u, 0x011Cu, r->a[0], 0x000454AEu); /* 0x04549C-0x0454AE */
    }
    /* player 2 (0x0454B2: skipped while bits 4-2 of A5-0x7E55 are set) */
    if ((rd8(m, a5 - 0x7E55u) & 0x1Cu) == 0u) {
        if (rd8(m, a5 - 0x3263u) != 0u && rd8(m, a5 - 0x3293u) != 0u) { /* 0x0454BC / 0x0454C2 */
            bclr7(m, a5 - 0x70B8u);             /* 0x0454C8 */
            block(m, r, 0x00610034u, 0x011Eu, 0x00084C0Eu, 0x000454E4u);
        } else if (rd8(m, a5 - 0x326Bu) == 2u && rd8(m, a5 - 0x327Fu) == 2u) { /* 0x0454EC / 0x0454F4 */
            score(m, r, rd32(m, a5 + 0x234u), 2u, 0x0004550Au); /* 0x0454FC-0x04550A */
            wr8(m, a5 - 0x70B8u, 0x84u);        /* 0x04550E */
            block(m, r, 0x00610034u, 0x0120u, 0x00084B60u, 0x0004552Au);
            lives(m, r, 0x244u, 0x311Au, 0x234u, 0x3124u); /* 0x04552E-0x04554A */
        } else {
            bclr7(m, a5 - 0x70B8u);             /* 0x045554 */
            blink(m, r, rd8(m, a5 - 0x327Fu), 0x0004556Au); /* 0x04555A-0x045564 */
            block(m, r, 0x00610034u, 0x011Cu, r->a[0], 0x0004557Cu); /* 0x04556A-0x04557C */
        }
    }
    /* hi-score (0x045580) */
    score(m, r, rd32(m, a5 + 0x220u), 0u, 0x0004558Eu);
    lives(m, r, 0x240u, 0x31FAu, 0x220u, 0x3204u); /* 0x045592-0x0455AE */
    wr8(m, a5 - 0x7098u, (uint8_t)(rd8(m, a5 - 0x7098u) | 0x80u)); /* 0x0455B6 bset #7 */
    block(m, r, 0x0061001Cu, 0x0124u, 0x00084B52u, 0x000455D2u); /* 0x0455BC-0x0455D2 */
    r->a[7] += 4u;                              /* 0x0455D6 rts */
    return 0;
}
