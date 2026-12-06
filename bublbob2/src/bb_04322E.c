/* ROM 0x04322E: floating bubble drift (object A6): update the air-current
 * nibbles of A6+0x29 from the map when the bubble enters a new cell
 * (0x043390), the push from overlapping bubbles (0x043706), then move by the
 * current (0x0432C8 and the speed tables 0x043338/0x04333A scaled by
 * A5+0x15A), pulled towards the player of A6+0x2A, kept inside the screen.
 * d7 is saved and restored. */
#include "bb_auto.h"

#define SETW(x, w) ((x) = ((x) & 0xFFFF0000u) | (uint16_t)(w))
#define SETB(x, b) ((x) = ((x) & 0xFFFFFF00u) | (uint8_t)(b))

static uint8_t field(const f3mem_t *m, f3regs_t *r, int sh) { return (uint8_t)((rd8(m, r->a[6] + 0x29u) >> sh) & 3u); }
static void setfield(const f3mem_t *m, f3regs_t *r, int sh, uint32_t v)
{
    uint32_t p = r->a[6] + 0x29u;

    wr8(m, p, (uint8_t)((rd8(m, p) & ~(3u << sh)) | ((v & 3u) << sh)));
}

/* one pass of the air-current cell scan (A1 = map cell, D7+1 cells at the
 * offsets of the word table tbl): field bits sh..sh+1 of A6+0x29 (0 = none,
 * 1/2 = the two directions given by the cell values q/p). Returns the index
 * of the cell that decided a mode-2 scan, -1 otherwise. */
static int scan(const f3mem_t *m, f3regs_t *r, uint32_t tbl, int sh, uint8_t p, uint8_t q)
{
    uint32_t a1 = r->a[1];
    uint8_t v, mode;
    int k;

    r->a[0] = tbl;                             /* lea tbl(pc),a0 */
    SETW(r->d[3], (uint16_t)r->d[7]);          /* move.w d7,d3 */
    r->d[5] = 3u;                              /* moveq #3,d5 */
    r->d[6] = 0u;                              /* moveq #0,d6 */
    mode = field(m, r, sh);                    /* bfextu */
    r->d[4] = mode;
    for (k = 0; ; k++) {
        SETW(r->d[4], rd16(m, r->a[0]));       /* move.w (a0)+,d4 */
        r->a[0] += 2u;
        v = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)r->d[4]);
        if (mode == 0u || mode == 1u) {
            if (v == (mode ? q : p))           /* the current already blowing the other way: keep */
                return -1;
            if (v == (mode ? p : q))
                r->d[5] = mode ? 0u : 1u;      /* moveq #1 / #0,d5 */
            SETB(r->d[4], v == 0u ? 0xFFu : 0u); /* tst.b ; seq d4 */
            SETB(r->d[6], (uint8_t)r->d[6] + (uint8_t)r->d[4]); /* add.b d4,d6 */
        } else {
            if (v == p) {                      /* bfclr */
                setfield(m, r, sh, 0u);
                return k;
            }
            if (v == q) {                      /* moveq #1,d4 ; bfins */
                r->d[4] = 1u;
                setfield(m, r, sh, 1u);
                return k;
            }
        }
        SETW(r->d[3], (uint16_t)((uint16_t)r->d[3] - 1u)); /* dbra d3 */
        if ((uint16_t)r->d[3] == 0xFFFFu)
            break;
    }
    if (mode == 0u || mode == 1u) {
        SETB(r->d[6], (uint8_t)r->d[6] + (uint8_t)r->d[7] + 1u); /* add.b d7,d6 ; addq.b #1,d6 ; beq */
        if ((uint8_t)r->d[6] != 0u)            /* not every cell empty */
            setfield(m, r, sh, r->d[5]);       /* bfins d5 */
    }
    return -1;
}

/* ROM 0x0433CC: air-current scan for a bubble that changed column: D0 = new
 * column (A6+6 / 8), D1 = old column (A6+0x1A / 8); from_cmp: entered at
 * 0x0433D8 from 0x043390 (the exg depends on the cmp there, not on D1). Scans
 * a 2x3 block (2x2 / 2x1 at the top and bottom rows) of the map A5-0xB22. */
void Bb_0433CC_scan(const f3mem_t *m, f3regs_t *r, int swap)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], t;
    uint16_t d2;

    if (swap) {                                /* 0x0433D8 bpl ; exg d0,d1 */
        t = r->d[0]; r->d[0] = r->d[1]; r->d[1] = t;
    }
    d2 = (uint16_t)((int16_t)(uint16_t)(rd16(m, a6 + 0x0Au) - 8u) >> 3); /* 0x0433DC-0x0433E2 */
    SETW(r->d[2], d2);
    if ((int16_t)d2 < 1) {                     /* 0x0433E4 cmpi.w #1 ; bmi */
        r->a[1] = a5 - 0x0ADAu + (uint32_t)(int32_t)(int16_t)r->d[0]; r->d[7] = 1u; /* 0x043408 */
    } else if (d2 == 1u) {
        r->a[1] = a5 - 0x0ADAu + (uint32_t)(int32_t)(int16_t)r->d[0]; r->d[7] = 3u; /* 0x043412 */
    } else if ((int16_t)d2 >= 0x1B) {          /* 0x0433EC */
        r->a[1] = a5 - 0x0756u + (uint32_t)(int32_t)(int16_t)r->d[0]; r->d[7] = 1u; /* 0x04341C */
    } else if (d2 == 0x1Au) {
        r->a[1] = a5 - 0x077Au + (uint32_t)(int32_t)(int16_t)r->d[0]; r->d[7] = 3u; /* 0x043426 */
    } else {
        r->d[2] = (uint32_t)d2 * 0x24u;        /* 0x0433F8 mulu.w #$24 */
        SETW(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x0433FC */
        r->a[1] = a5 - 0x0B22u + (uint32_t)(int32_t)(int16_t)r->d[2]; /* 0x0433FE */
        r->d[7] = 5u;                          /* 0x043404 */
    }
    scan(m, r, 0x0004344Cu, 0, 2u, 1u);        /* 0x04342E-0x0434D6 */
    scan(m, r, 0x0004344Cu, 2, 3u, 4u);        /* 0x0434DC-0x043576 */
    r->a[7] += 4u;                             /* 0x043704 rts */
}

/* ROM 0x043580: the same for a bubble that changed row (entered from 0x043390
 * with the flags of its cmp): a 3x2 block (3x1 at the edges) */
static void h_043580(const f3mem_t *m, f3regs_t *r, int swap)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], t;
    uint16_t d2, d0;
    uint8_t mode;
    int k;

    if (swap) {                                /* 0x043580 bpl ; exg d0,d1 */
        t = r->d[0]; r->d[0] = r->d[1]; r->d[1] = t;
    }
    d0 = (uint16_t)r->d[0];
    d2 = (uint16_t)((int16_t)(uint16_t)(rd16(m, a6 + 6u) - 8u) >> 3); /* 0x043584-0x04358A */
    SETW(r->d[2], d2);
    if ((int16_t)(uint16_t)(d0 - 2u) < 0) {    /* 0x04358C cmpi.w #2 ; bmi */
        r->a[1] = a5 - 0x0ADAu + (uint32_t)(int32_t)(int16_t)d2; r->d[7] = 2u; /* 0x0435AA */
    } else if ((int16_t)(uint16_t)(d0 - 0x1Bu) >= 0) { /* 0x043592 */
        r->a[1] = a5 - 0x0756u + (uint32_t)(int32_t)(int16_t)d2; r->d[7] = 2u; /* 0x0435B4 */
    } else {
        r->d[3] = (uint32_t)d0 * 0x24u;        /* 0x043598 move.w d0,d3 ; mulu.w #$24 */
        SETW(r->d[2], (uint16_t)(d2 + (uint16_t)r->d[3])); /* 0x04359E */
        r->a[1] = a5 - 0x0B22u + (uint32_t)(int32_t)(int16_t)r->d[2]; /* 0x0435A0 */
        r->d[7] = 5u;                          /* 0x0435A6 */
    }
    /* first pass, table 0x0435D6; its "other" loop (mode 2) dbra's into the
     * copy at 0x0434B4 and so ends in 0x0433CC's second pass, table 0x04344C */
    mode = field(m, r, 0);
    k = scan(m, r, 0x000435D6u, 0, 2u, 1u);    /* 0x0435BC-0x043660 */
    if (mode >= 2u && k != 0)
        scan(m, r, 0x0004344Cu, 2, 3u, 4u);    /* 0x0434DC (via 0x043650 dbra 0x0434B4) */
    else
        scan(m, r, 0x000435D6u, 2, 3u, 4u);    /* 0x043666-0x0436FE */
    r->a[7] += 4u;                             /* 0x043704 rts */
}

/* ROM 0x043390: an unset current (0xF) becomes 3; scan the map when the
 * bubble's cell changed since last frame (A6+0x1A/0x1E: column, then row) */
static void h_043390(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0, d1;

    r->d[0] = rd8(m, a6 + 0x29u) & 0x0Fu;      /* 0x043390 bfextu {4:4} */
    if ((uint8_t)r->d[0] == 0x0Fu) {           /* 0x043396 */
        SETB(r->d[0], 3u);                     /* 0x04339C */
        wr8(m, a6 + 0x29u, (uint8_t)((rd8(m, a6 + 0x29u) & 0xF0u) | 3u)); /* 0x0433A0 */
    }
    d0 = (uint16_t)((int16_t)rd16(m, a6 + 6u) >> 3); /* 0x0433A6 */
    d1 = (uint16_t)((int16_t)rd16(m, a6 + 0x1Au) >> 3); /* 0x0433AC */
    SETW(r->d[0], d0); SETW(r->d[1], d1);
    if (d1 != d0) {                            /* 0x0433B2 cmp.w d0,d1 ; bne 0x0433D8 */
        Bb_0433CC_scan(m, r, ((uint16_t)(d1 - d0) & 0x8000u) != 0u);
        return;
    }
    d0 = (uint16_t)((int16_t)rd16(m, a6 + 0x0Au) >> 3); /* 0x0433B6 */
    d1 = (uint16_t)((int16_t)rd16(m, a6 + 0x1Eu) >> 3); /* 0x0433BC */
    SETW(r->d[0], d0); SETW(r->d[1], d1);
    if (d1 != d0) {                            /* 0x0433C2 bne 0x043580 */
        h_043580(m, r, ((uint16_t)(d1 - d0) & 0x8000u) != 0u);
        return;
    }
    r->a[7] += 4u;                             /* 0x0433C8 bra 0x043704 (rts) */
}

/* ROM 0x043706: unless A5+0x36E bits 0-1 are set, the first of the 24
 * floating bubbles at A5-0x66B8 (0x40 apart, not A6) within 16 pixels gives
 * the push direction from the 32x32 table 0x043992 (A6+0x28 counts the
 * frames in contact, cleared when none); every floating one bumps A5+0x358. */
static void h_043706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0;
    uint16_t d0, d1;
    uint8_t d7 = 0x0Fu;
    int i;

    if (rd8(m, a5 + 0x36Eu) & 0x03u)           /* 0x043706 bftst {6:2} */
        goto out;
    a0 = a5 - 0x66B8u;                         /* 0x043710 */
    r->a[1] = 0x00043992u;                     /* 0x043714 */
    for (i = 0x17; ; i--) {
        if ((rd8(m, a0) & 0x80u) && a0 != a6 && (rd8(m, a0 + 1u) & 0x20u)) { /* 0x043720-0x04372A */
            wr16(m, a5 + 0x358u, (uint16_t)(rd16(m, a5 + 0x358u) + 1u)); /* 0x043732 */
            d0 = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, a0 + 6u)); /* 0x043736 */
            SETW(r->d[0], d0);
            if (!((uint16_t)(d0 - 0x10u) & 0x8000u) || ((uint16_t)(d0 + 0x10u) & 0x8000u))
                goto next;                     /* 0x04373E / 0x043744 */
            d1 = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a0 + 0x0Au)); /* 0x04374A */
            SETW(r->d[1], d1);
            if (!((uint16_t)(d1 - 0x10u) & 0x8000u) || ((uint16_t)(d1 + 0x10u) & 0x8000u))
                goto next;                     /* 0x043752 / 0x043758 */
            d1 = (uint16_t)(d1 << 5);          /* 0x04375E asl.w #5 */
            SETW(r->d[1], d1);
            d0 = (uint16_t)(d0 + d1);          /* 0x043760 */
            SETW(r->d[0], d0);
            d7 = rd8(m, 0x00043992u + (uint32_t)(int32_t)(int16_t)d0); /* 0x043762 */
            wr8(m, a6 + 0x28u, (uint8_t)(rd8(m, a6 + 0x28u) + 1u)); /* 0x043766 */
            r->a[0] = a0;
            SETW(r->d[2], (uint16_t)i);
            goto set;
        }
next:
        a0 += 0x40u;                           /* 0x04376C */
        if (i == 0)
            break;
    }
    r->a[0] = a0;
    SETW(r->d[2], 0xFFFFu);
    wr8(m, a6 + 0x28u, 0u);                    /* 0x043774 */
set:
    SETB(r->d[7], d7);
    wr8(m, a6 + 0x29u, (uint8_t)((rd8(m, a6 + 0x29u) & 0x0Fu) | (uint8_t)(d7 << 4))); /* 0x04377A bfins d7,{0:4} */
out:
    r->a[7] += 4u;                             /* 0x043780 rts */
}

/* N flag of cmpi.l #c,x */
static int lt(uint32_t x, uint32_t c) { return ((x - c) & 0x80000000u) != 0u; }

/* ROM 0x0432C8: push from the bubble contact direction (A6+0x29 high nibble),
 * stronger (>>7 instead of >>8) after 4 frames of contact, x1.5 */
static void h_0432C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, d1, d6, d7;

    d0 = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a6 + 0x28u) >> 2); /* 0x0432C8-0x0432CC */
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0xFFu);    /* 0x0432CE andi.w #$ff */
    if (!((uint16_t)((uint16_t)d0 - 1u) & 0x8000u)) /* 0x0432D2 cmpi.w #1 ; bmi */
        SETW(d0, 1u);                          /* 0x0432D8 */
    SETW(d0, (uint16_t)-(uint16_t)((uint16_t)d0 - 8u)); /* 0x0432DC subq.w #8 ; neg.w */
    d1 = rd8(m, a6 + 0x29u) >> 4;              /* 0x0432E0 bfextu {0:4} */
    d6 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x0004333Au + d1 * 4u) * (int32_t)(int16_t)rd16(m, a5 + 0x15Au)); /* 0x0432E6-0x0432EA */
    d6 = (uint32_t)((int32_t)d6 >> (d0 & 63u)); /* 0x0432EE asr.l d0,d6 */
    r->d[2] = (uint32_t)((int32_t)d6 >> 1);    /* 0x0432F0-0x0432F2 */
    d6 += r->d[2];
    d6 += rd32(m, a6 + 6u);                    /* 0x0432F6 */
    d7 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00043338u + d1 * 4u) * (int32_t)(int16_t)rd16(m, a5 + 0x15Au)); /* 0x0432FA-0x0432FE */
    d7 = (uint32_t)((int32_t)d7 >> (d0 & 63u)); /* 0x043302 */
    r->d[2] = (uint32_t)((int32_t)d7 >> 1);    /* 0x043304-0x043306 */
    d7 += r->d[2];
    d7 += rd32(m, a6 + 0x0Au);                 /* 0x04330A */
    if (!lt(d6, 0x00180000u) && lt(d6, 0x01280000u) && !lt(d7, 0x00200000u) && lt(d7, 0x00D00000u)) { /* 0x04330E-0x04332C */
        wr32(m, a6 + 6u, d6);                  /* 0x04332E */
        wr32(m, a6 + 0x0Au, d7);               /* 0x043332 */
    }
    r->d[0] = d0; r->d[1] = d1; r->d[6] = d6; r->d[7] = d7;
    r->a[7] += 4u;                             /* 0x043336 rts */
}

static int s_04322E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp0 = r->a[7], sd7 = r->d[7], d0, d2, d5 = 0u, d7;

    r->a[7] -= 4u;                             /* 0x04322E movem.l d7,-(a7) */
    wr32(m, r->a[7], sd7);
    push_long(m, r, 0x00043236u);              /* 0x043232 bsr.w 0x043390 */
    h_043390(m, r);
    push_long(m, r, 0x0004323Au);              /* 0x043236 bsr.w 0x043706 */
    h_043706(m, r);
    push_long(m, r, 0x0004323Eu);              /* 0x04323A bsr.w 0x0432C8 */
    h_0432C8(m, r);
    d0 = rd8(m, a6 + 0x29u) & 0x0Fu;           /* 0x04323E bfextu {4:4} */
    d2 = rd8(m, a6 + 0x2Au) >> 6;              /* 0x043246 bfextu {0:2} */
    if ((uint8_t)d2 != 3u) {                   /* 0x04324C */
        uint32_t d3 = (rd8(m, a6 + 0x2Au) >> 4) & 3u; /* 0x043252 bfextu {2:2} */
        uint32_t a0 = rd32(m, 0x000432C0u + d3 * 4u); /* 0x043258 */

        r->d[3] = d3;
        r->a[0] = a0;
        d7 = rd32(m, a0 + 6u) - rd32(m, a0 + 0x1Au); /* 0x04325E-0x043262 */
        if (d7 & 0x80000000u)                  /* 0x043266 bpl ; neg.l */
            d7 = (uint32_t)-d7;
        d5 = rd32(m, a5 + 0x158u) << 9;        /* 0x04326A-0x043270 */
        if ((d7 - d5) & 0x80000000u) {         /* 0x043272 cmp.l d5,d7 ; bpl ; exg */
            uint32_t t = d5; d5 = d7; d7 = t;
        }
        r->d[7] = d7;
        if ((uint8_t)d2 == 0u)                 /* 0x043278 tst.b d2 ; bne */
            d5 = (uint32_t)-d5;                /* 0x04327C neg.l d5 */
    }
    d2 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x0004333Au + d0 * 4u) * (int32_t)(int16_t)rd16(m, a5 + 0x15Au)); /* 0x04327E-0x043284 */
    d2 = (uint32_t)((int32_t)d2 >> 8);         /* 0x043288 asr.l #8 */
    d2 += rd32(m, a6 + 6u) + d5;               /* 0x04328A-0x04328E */
    if (!lt(d2, 0x00180000u) && lt(d2, 0x01280000u)) /* 0x043290-0x04329E */
        wr32(m, a6 + 6u, d2);                  /* 0x0432A0 */
    d2 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00043338u + d0 * 4u) * (int32_t)(int16_t)rd16(m, a5 + 0x15Au)); /* 0x0432A4-0x0432AA */
    d2 = (uint32_t)((int32_t)d2 >> 8);         /* 0x0432AE */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d2); /* 0x0432B0 */
    r->d[0] = d0; r->d[2] = d2; r->d[5] = d5;
    r->d[7] = rd32(m, sp0 - 4u);               /* 0x0432B4 move.l (a7)+,d7 */
    r->a[7] = sp0 + 4u;                        /* 0x0432B6 rts */
    return 0;
}

int Bb_04322E(const f3mem_t *m, f3regs_t *r)
{
    return s_04322E(m, r);
}
