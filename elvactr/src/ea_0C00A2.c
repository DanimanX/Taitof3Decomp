/* ROM 0x0C00A2: one frame of the elevator-door/step object at A4. Arms the
 * A4+0xA8/0xAA copy of the mode and cell pointer, bumps the per-frame counter
 * A4+0x834 and counts A4+0x84 down; while it is still positive the frame ends
 * there. Otherwise it advances the A4+0x82 record index inside the cell list
 * *(*(A4+0x72)), flips A4+0x6A when the previous frame flagged 0x7C, switches
 * A4+0x72/0x76 to the newly selected record, re-resolves the cell at
 * A4+0xB2 into A4+0x9C, seeds the frame timer from the cell's +4 word and
 * refreshes the corner pairs (0x0BFA96), the eased target box (0x0C019E) and
 * the collision box (0x0C04A2). The saved CCR decides whether the closing
 * block re-anchors A4+0xAA/0xBA/0xBE/0x83E from the side-4 corner. */
#include "ea_auto.h"

static uint32_t swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BFA46: read the packed signed-byte cell offset of side `side` from the
 * table at `tbl` (+0xA + side*2, high byte = x, low byte = y) and mirror x
 * inside the sprite cell when the attribute word is non-zero. */
static void h_BFA46(const f3mem_t *m, uint32_t tbl, uint16_t side, uint16_t attr,
                    uint32_t *xp, uint32_t *yp)
{
    uint32_t d0 = 0u, d1 = 0u, d2 = side;

    if ((int16_t)side >= 0) {
        if ((uint16_t)side <= 3u && attr != 0u)   /* 0x0BFA58 cmpi #3 ; bhi */
            d2 = (uint16_t)(side ^ 1u);           /* 0x0BFA64 eori.w #1,d2 */
        /* 0x0BFA68 move.w $a(a0,d2.w*2),d1 (extension 0x220A: scale 2) */
        d1 = rd16(m, tbl + 0x000Au + (uint32_t)(int16_t)d2 * 2u);
        /* 0x0BFA6C bfexts d1{16:8},d0 ; 0x0BFA70 ext.w d1 */
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)((d1 >> 8) & 0xFFu);
        d1 = (uint32_t)(int32_t)(int16_t)(int8_t)(d1 & 0xFFu);
    }
    if (attr != 0u) {                             /* 0x0BFA72 tst.w $1a(a7) */
        uint32_t t;

        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - (uint16_t)d0);  /* neg.w */
        t = rd16(m, rd32(m, tbl) + 2u);           /* 0x0BFA7A move.w ([a0],$2),d2 */
        t = (uint16_t)((t + 1u) << 4);
        t = (uint16_t)(t - 1u);
        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)d0 + (uint16_t)t);
    }
    *xp = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    *yp = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
}

/* 0x0BFA96: refresh the five cell corner pairs A4+0xD2..0xE4 from A4+0x9C.
 * Leaves D3 = *(A4+0x9C) and D4 = (D4 & 0xFFFF0000)|word(A4+0x6A) behind, and
 * the caller's 0x0C04A2 uses that D4 as its second side. */
static void h_BFA96(const f3mem_t *m, uint32_t a4, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t side, x, y;

    if (rd16(m, a4 + 0x080u) == 0u)               /* 0x0BFA96 tst.w $80(a4) */
        return;
    *d3p = rd32(m, a4 + 0x09Cu);                  /* 0x0BFA9E move.l $9c(a4),d3 */
    *d4p = set_word(*d4p, rd16(m, a4 + 0x06Au));  /* 0x0BFAA2 move.w $6a(a4),d4 */
    for (side = 0u; side < 5u; ++side) {          /* 0x0BFAA6..0x0BFB18 */
        h_BFA46(m, *d3p, (uint16_t)side, (uint16_t)*d4p, &x, &y);
        wr16(m, a4 + 0x0D2u + side * 4u, (uint16_t)x);
        wr16(m, a4 + 0x0D4u + side * 4u, (uint16_t)y);
    }
}

/* 0x0C04A2: refresh the collision box A4+0x8E..0x94; D4 = the side value. */
static void h_C04A2(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *d2p, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p, d4 = *d4p, a0, x, y;

    /* 0x0C04A2 tst.w ([$72,a4],$c) */
    if (rd16(m, rd32(m, a4 + 0x072u) + 0x0Cu) != 0u) {
        a0 = rd32(m, a4 + 0x09Cu) + 0x1Cu;                 /* 0x0C04AC */
        d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a0));      /* 0x0C04B4 */
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u)); /* 0x0C04B6 */
        d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(rd16(m, a0 + 2u) & 0xFFu)); /* 0x0C04BE */
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);     /* 0x0C04C0 */
        d0 = set_word(d0, asr16((uint16_t)d0, 1));          /* 0x0C04C2 */
        if (rd16(m, a4 + 0x06Au) != 0u) {                   /* 0x0C04C4 */
            a0 = rd32(m, rd32(m, a4 + 0x09Cu));             /* 0x0C04CA double load */
            d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 2u) + 1u));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));
        }
        wr16(m, a4 + 0x08Eu, (uint16_t)d0);
        wr16(m, a4 + 0x090u, (uint16_t)d2);
        wr16(m, a4 + 0x092u, (uint16_t)d0);
        wr16(m, a4 + 0x094u, (uint16_t)d2);
        *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
        return;
    }
    d3 = rd16(m, rd32(m, a4 + 0x09Cu) + 8u);               /* 0x0C04F0 */
    if ((uint16_t)d3 <= 3u) {                              /* 0x0C04F8 bhi */
        if (rd16(m, a4 + 0x06Au) != 0u)
            d3 = (uint16_t)(d3 ^ 1u);
    }
    h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d3, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = set_word(d0, (uint16_t)x);                        /* 0x0C0518 */
    d1 = set_word(d1, (uint16_t)y);                        /* 0x0C051A */
    d2 = set_word(d2, rd16(m, a4 + 0x0E6u));   /* 0x0C051E move.w $e6(a4),d2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
    if ((int16_t)d0 < (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0530 move.w d2,d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x0E8u));   /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
    if ((int16_t)d0 > (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0544 */
    wr16(m, a4 + 0x08Eu, (uint16_t)d0);
    wr16(m, a4 + 0x090u, (uint16_t)d1);
    if ((uint16_t)d4 <= 3u)                                /* 0x0C054E bhi */
        d4 = (uint16_t)(d4 ^ 1u);
    h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d4, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = set_word(d0, (uint16_t)x);                        /* 0x0C056A */
    d1 = set_word(d1, (uint16_t)y);                        /* 0x0C056C */
    d2 = set_word(d2, rd16(m, a4 + 0x0E6u));   /* 0x0C051E move.w $e6(a4),d2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
    if ((int16_t)d0 < (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0530 move.w d2,d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x0E8u));   /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
    if ((int16_t)d0 > (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0544 */
    wr16(m, a4 + 0x092u, (uint16_t)d0);
    wr16(m, a4 + 0x094u, (uint16_t)d1);
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
}

int Ea_0C00A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint16_t ccr = (uint16_t)(r->sr & 0xFFu);

    wr16(m, a4 + 0x07Eu, 0u);                            /* 0x0C00A2 clr.w $7e(a4) */
    wr16(m, a4 + 0x080u, 0u);                            /* 0x0C00A6 clr.w $80(a4) */
    wr16(m, a4 + 0x0A8u, rd16(m, a4 + 0x06Au));          /* 0x0C00AA */
    wr32(m, a4 + 0x0AAu, rd32(m, a4 + 0x09Cu));          /* 0x0C00B0 */

    push_word(m, r, ccr);                                /* 0x0C00B6 move.w ccr,-(a7) */

    wr16(m, a4 + 0x834u, (uint16_t)(rd16(m, a4 + 0x834u) + 1u)); /* 0x0C00B8 */
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x084u) - 1u); /* 0x0C00BC subq.w */

        wr16(m, a4 + 0x084u, t);
        if ((int16_t)t <= 0) {                           /* 0x0C00C0 bgt.w $c0154 */
            wr16(m, a4 + 0x080u, 0xFFFFu);               /* 0x0C00C4 */
            wr16(m, a4 + 0x082u, (uint16_t)(rd16(m, a4 + 0x082u) + 1u)); /* 0x0C00CA */
            d0 = set_word(d0, rd16(m, a4 + 0x082u));     /* 0x0C00CE */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 16); /* 0x0C00D2 muls.w #$10 */
            a0 = rd32(m, rd32(m, a4 + 0x072u));          /* 0x0C00D6 memory indirect */
            /* 0x0C00DC tst.w (a0,d0.w) ; 0x0C00E0 bpl.b $c011a */
            if ((int16_t)rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d0) < 0) {
                if (rd16(m, a4 + 0x07Cu) != 0u)          /* 0x0C00E2 */
                    wr16(m, a4 + 0x06Au,                   /* 0x0C00E8 eori.w #1 */
                         (uint16_t)(rd16(m, a4 + 0x06Au) ^ 1u));
                wr16(m, a4 + 0x07Cu, 0u);                /* 0x0C00EE */
                d0 = 0u;                                 /* 0x0C00F2 moveq #$0 */
                a0 = rd32(m, a4 + 0x076u);               /* 0x0C00F4 */
                wr32(m, a4 + 0x072u, a0);                /* 0x0C00F8 */
                wr32(m, a4 + 0x076u, rd32(m, a0 + 8u));  /* 0x0C00FC */
                wr16(m, a4 + 0x082u, 0u);                /* 0x0C0102 */
                a0 = rd32(m, rd32(m, a4 + 0x072u));      /* 0x0C0106 */
                wr16(m, a4 + 0x07Eu, 0xFFFFu);           /* 0x0C010C */
                wr16(m, a4 + 0x834u, 0u);                /* 0x0C0112 */
                wr16(m, a4 + 0x07Au, 0u);                /* 0x0C0116 */
            }
            a0 += (uint32_t)(int16_t)(uint16_t)d0;       /* 0x0C011A adda.w d0,a0 */
            wr32(m, a4 + 0x0AEu, a0);                    /* 0x0C011C */
            d1 = set_word(d1, rd16(m, a4 + 0x0B2u));     /* 0x0C0120 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2)); /* 0x0C0124 lsl.w #2 */
            a0 = rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)d1); /* 0x0C0126 */
            wr32(m, a4 + 0x09Cu, a0);                    /* 0x0C012A */
            /* 0x0C012E bftst $20(a0){10:1} ; sne.b d0 ; andi.w #$1,d0 -
             * bit offset 10 from the MSB of the byte at A0+0x20: byte 1,
             * third bit -> mask 0x20 */
            d0 = ((rd8(m, a0 + 0x21u) & 0x20u) != 0u) ? 1u : 0u;
            wr16(m, a4 + 0x07Cu,                          /* 0x0C013A or.w d0,$7c(a4) */
                 (uint16_t)(rd16(m, a4 + 0x07Cu) | (uint16_t)d0));
            wr16(m, a4 + 0x084u, rd16(m, a0 + 4u));      /* 0x0C013E */
            {
                uint32_t a0saved = a0;

                push_long(m, r, a0);                     /* 0x0C0144 move.l a0,-(a7) */
                h_BFA96(m, a4, &d3, &d4);                /* 0x0C0146 bsr $bfa96 */
                /* 0x0C014A bsr $c019e - the callee works on the live register
                 * file, so hand it the current D0-D4/A0 and read them back. */
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
                r->d[3] = d3; r->d[4] = d4; r->a[0] = a0;
                push_long(m, r, 0x0C014Eu);
                Ea_0C019E(m, r);
                d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
                d3 = r->d[3]; d4 = r->d[4]; a0 = r->a[0];
                h_C04A2(m, a4, &d0, &d1, &d2, &d3, &d4); /* 0x0C014E bsr $c04a2 */
                a0 = a0saved;                            /* 0x0C0152 movea.l (a7)+,a0 */
            }
        }
    }

    r->a[7] += 2u;                                       /* 0x0C0154 move.w (a7)+,ccr */
    if ((ccr & 0x04u) != 0u) {                           /* 0x0C0156 bne.b $c0194 */
        uint32_t x, y;

        wr32(m, a4 + 0x0AAu, a0);                        /* 0x0C0158 */
        d0 = 4u;                                         /* 0x0C015C moveq #$4,d0 */
        /* 0x0C015E..0x0C016A jsr $bfa46 (tbl, side 4, attr $6a) */
        h_BFA46(m, rd32(m, a4 + 0x09Cu), 4u, rd16(m, a4 + 0x06Au), &x, &y);
        d0 = set_word(d0, (uint16_t)x);                  /* 0x0C0170 move.w (a7)+,d0 */
        d1 = set_word(d1, (uint16_t)y);                  /* 0x0C0172 move.w (a7)+,d1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C0176 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C017A */
        wr16(m, a4 + 0x0BAu, (uint16_t)d0);              /* 0x0C017E */
        wr16(m, a4 + 0x0BEu, (uint16_t)d1);              /* 0x0C0182 */
        d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C0186 move.w d0,d1 */
        d0 = swap32(d0);                                 /* 0x0C0188 swap d0 */
        d0 = set_word(d0, (uint16_t)d1);                 /* 0x0C018A move.w d1,d0 */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C018C */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C0190 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;                                  /* 0x0C0194 rts */
    return 0;
}
