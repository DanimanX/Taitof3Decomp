/* ROM 0x0A3768: one frame of the test-mode colour-bar screen. It draws the
 * frame box around the record at *(A5-0x7820) through 0x0A30C0(a0, 0x12, 9, 6),
 * then prints the top and bottom border rows of the same record (x+1, y+2)
 * through 0x0A366E and yields with trap #5. The capture is taken with
 * A5-0x7820 pointing at a live record and ends at the trap, so this file
 * covers 0x0A376C..0x0A3794.
 *
 *   0A3768  movem.l d0-d2/a0-a2,-(a7)
 *   0A376C  a0 = *(A5-0x7820) ; 0x0A30C0(a0, 0x12, 9, 6)   (frame box)
 *   0A3786  d1 = word (a0) + 1 ; d2 = word 2(a0) + 2 ; 0x0A366E(d1, d2)
 *   0A3794  trap #5                                        <- exit PC
 */
#include "ea_auto.h"

/* 0x0A30C0: draw a 0x12 by 9 box into the tile plane at 0x61C000, using the
 * tile coordinates stored at (a0) and 2(a0). D0-D5 and A0/A1 are saved and
 * restored; the tile writes are double-height (the 0x8000 bit marks the odd
 * rows of the same cell). */
static void h_0A30C0(const f3mem_t *m, uint16_t d2in,
                     uint16_t d3in, uint16_t d4in, uint32_t rec)
{
    uint32_t a0, a1;
    uint16_t d0, d1, d2, d3, d4;

    d2 = d2in;                                   /* 0x0A30C4 move.w $24(a7),d2 */
    d3 = d3in;                                   /* 0x0A30C8 move.w $26(a7),d3 */
    d4 = d4in;                                   /* 0x0A30CC move.w $28(a7),d4 */
    a0 = rec;                                    /* 0x0A30D0 movea.l $2a(a7),a0 */
    d0 = rd16(m, a0);                            /* 0x0A30D4 move.w (a0)+,d0 */
    d1 = rd16(m, a0 + 2u);                       /* 0x0A30D6 move.w (a0)+,d1 */
    a0 = 0x0061C000u;                            /* 0x0A30D8 */
    d0 = (uint16_t)(d0 + d0);                    /* 0x0A30DE add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                    /* 0x0A30E0 lsl.w #7,d1 */
    a0 = (a0 + d0) & 0xFFFFFFFFu;                /* 0x0A30E2 adda.w */
    a0 = (a0 + d1) & 0xFFFFFFFFu;                /* 0x0A30E4 adda.w */
    d4 = (uint16_t)(d4 << 9);                    /* 0x0A30E6/0x0A30E8 */

    d0 = d2;                                     /* 0x0A30EA move.w d2,d0 */
    d1 = d3;                                     /* 0x0A30EC move.w d3,d1 */
    d0 = (uint16_t)(d0 - 1u);                    /* 0x0A30EE */
    d1 = (uint16_t)(d1 - 1u);                    /* 0x0A30F0 */
    d0 = (uint16_t)(d0 + d0);                    /* 0x0A30F2 add.w d0,d0 */
    d1 = (uint16_t)(d1 << 7);                    /* 0x0A30F4 lsl.w #7,d1 */
    a1 = a0 + 2u;                                /* 0x0A30F6 */
    d2 = (uint16_t)(d2 - 3u);                    /* 0x0A30FA subq.w #3,d2 */

    /* 0x0A30FC..0x0A3114: the top edge, one 2-tile step per column */
    {
        uint16_t col = (uint16_t)((d4 & 0xFF00u) | 2u); /* 0x0A30FC move.b #2,d4 */
        for (;;) {
            uint16_t d5 = rd16(m, a1);           /* 0x0A3100 move.w (a1),d5 */
            if ((int8_t)(d5 & 0xFFu) < 0x20)     /* 0x0A3102 cmpi.b #$20 ; bge */
                wr16(m, a1, col);                /* 0x0A310A move.w d4,(a1) */
            wr16(m, a1 + d1, col);               /* 0x0A310C */
            a1 += 2u;                            /* 0x0A3110 */
            d2 = (uint16_t)(d2 - 1u);            /* 0x0A3114 dbra d2 */
            if (d2 == 0xFFFFu)
                break;
        }
        d4 = col;
    }

    /* 0x0A3118..0x0A313A: the body rows */
    a1 = a0 + 0x80u;                             /* 0x0A3118 lea.l $80(a0),a1 */
    d3 = (uint16_t)(d3 - 3u);                    /* 0x0A311C subq.w #3,d3 */
    for (;;) {
        d4 = (uint16_t)((d4 & 0xFF00u) | 3u);    /* 0x0A311E move.b #3,d4 */
        wr16(m, a1, d4);                         /* 0x0A3122 */
        wr16(m, a1 + d0, d4);                    /* 0x0A3124 */
        {
            uint16_t d2v = 2u;                   /* 0x0A3128 move.w #2,d2 */
            for (;;) {
                wr16(m, a1 + d2v, 0u);           /* 0x0A312C clr.w (a1,d2) */
                d2v = (uint16_t)(d2v + 2u);      /* 0x0A3130 */
                if ((int16_t)d2v >= (int16_t)d0) /* 0x0A3132 cmp.w d0,d2 ; blt */
                    break;
            }
        }
        a1 += 0x80u;                             /* 0x0A3136 lea.l $80(a1),a1 */
        d3 = (uint16_t)(d3 - 1u);                /* 0x0A313A dbra d3 */
        if (d3 == 0xFFFFu)
            break;
    }

    /* 0x0A313E..0x0A316E: the bottom edge */
    d4 = (uint16_t)((d4 & 0xFF00u) | 4u);        /* 0x0A313E move.b #4,d4 */
    wr16(m, a0, d4);                             /* 0x0A3142 */
    d4 = (uint16_t)(d4 | 0x8000u);               /* 0x0A3144 bset.b #$f,d4 */
    wr16(m, a0 + d1, d4);                        /* 0x0A3148 */
    d4 = (uint16_t)(d4 & 0x7FFFu);               /* 0x0A314C bclr.b #$f,d4 */
    a0 = (a0 + d0) & 0xFFFFFFFFu;                /* 0x0A3150 adda.w d0,a0 */
    d4 = (uint16_t)((d4 & 0xFF00u) | 5u);        /* 0x0A3152 move.b #5,d4 */
    d4 = (uint16_t)(d4 & 0x7FFFu);               /* 0x0A3156 bclr.b #$f,d4 */
    {
        uint16_t d5 = rd16(m, a0);               /* 0x0A315A */
        if ((int8_t)(d5 & 0xFFu) < 0x20)         /* 0x0A315C cmpi.b #$20 ; bge */
            wr16(m, a0, d4);                     /* 0x0A3164 */
    }
    d4 = (uint16_t)(d4 | 0x8000u);               /* 0x0A3166 bset.b #$f,d4 */
    wr16(m, a0 + d1, d4);                        /* 0x0A316A */
}

int Ea_0A3768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t rec;
    uint16_t d1, d2;

    /* 0x0A3768 movem.l d0-d2/a0-a2,-(a7) */
    r->a[7] = sp0 - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    rec = rd32(m, a5 - 0x7820u);                 /* 0x0A376C movea.l -$7820(a5),a0 */
    r->a[0] = rec;

    /* 0x0A3770..0x0A377E: 0x0A30C0(rec, 0x12, 9, 6) */
    r->a[7] -= 10u;
    wr32(m, r->a[7] + 6u, rec);
    wr16(m, r->a[7] + 4u, 0x0006u);
    wr16(m, r->a[7] + 2u, 0x0009u);
    wr16(m, r->a[7] + 0u, 0x0012u);
    h_0A30C0(m, 0x0012u, 0x0009u, 0x0006u, rec);
    r->a[7] += 10u;                              /* 0x0A3782 lea.l $a(a7),a7 */
    r->a[0] = rec;

    /* 0x0A3786 move.w (a0),d1 ; addq.w #1,d1 ; 0x0A378A move.w 2(a0),d2 ;
     * 0x0A378E addq.w #2,d2 */
    d1 = (uint16_t)(rd16(m, rec) + 1u);
    d2 = (uint16_t)(rd16(m, rec + 2u) + 2u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;

    /* 0x0A3790 bsr.w $a366e */
    push_long(m, r, 0x0A3794u);
    if (Ea_0A366E(m, r) < 0)
        return -1;

    /* 0x0A3794 trap #5 is the exit PC: the caller's saved registers are still
     * in the movem frame, which stays on the stack for the next frame. */
    return 0;
}
