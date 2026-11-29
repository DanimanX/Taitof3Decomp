/* ROM 0x156892: blink timer of the panel object at A4.  While A5+0x4DC8 is
 * clear it ages the A4+0xD4 countdown and, when it expires, fills the
 * 0x626200/0x6262xx strip with the word at A1+2 (A1 = the long at A4+0xD6) and
 * steps A1 on by 4; a negative word there instead fills the strip with 0xBBBB,
 * decrements A5+0x3790 and ends in the 0x3B96 tail.  The normal exit continues
 * through the 0x3AA6 tail (A0 = *(A4+0x18)). */
#include "ea_auto.h"

/* 0x150D78: fill 0x1D0 bytes at A0 (arg long + the sign-extended A5-0x7EC0
 * bias + 0x1D0) with the repeated long (argword<<16 | argword), i.e. the
 * fifteen movem.l d0-d7 stores the ROM does after loading every data register
 * with the same swapped word.  D0-D7 and A6 are restored; A0 survives. */
static void h_150D78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    unsigned i;

    wr32(m, a6, r->a[6]);                            /* 0x150D78 link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6 - 32u;                              /* 0x150D7C movem.l d0-d7 */
    for (i = 0; i < 8u; ++i)
        wr32(m, r->a[7] + (uint32_t)i * 4u, r->d[i]);

    if (rd16(m, r->a[5] + 0x1C36u) == 0u) {          /* 0x150D80 tst/bne */
        uint32_t a0 = rd32(m, a6 + 8u);              /* 0x150D88 */
        uint16_t v = rd16(m, a6 + 12u);              /* 0x150D90 */
        uint32_t fill;

        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EC0u); /* 0x150D8C */
        a0 += 0x1D0u;                                /* 0x150D94 lea $1d0(a0) */
        fill = ((uint32_t)v << 16) | v;              /* 0x150D98..0x150D9C swap */
        for (i = 0; i < 0x1D0u / 4u; ++i)            /* 0x150DAC..0x150DE4 */
            wr32(m, a0 - 0x1D0u + (uint32_t)i * 4u, fill);
        a0 -= 0x1D0u;                                /* 15 predecrements */
        r->a[0] = a0;
    }

    /* 0x150DE8 movem.l (a7)+,d0-d7 ; 0x150DEC unlk a6 */
    for (i = 0; i < 8u; ++i)
        r->d[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    r->a[6] = rd32(m, a6);
    r->a[7] = a6 + 8u;                               /* 0x150DEE rts */
}

int Ea_156892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t w;

    /* 0x156892 tst.w $4DC8(a5) ; 0x156896 bne.w $1568CC */
    if (rd16(m, a5 + 0x4DC8u) != 0u)
        goto tail_A18;

    /* 0x15689A subq.w #1,$D4(a4) ; 0x15689E bge.w $1568CC */
    w = (uint16_t)(rd16(m, a4 + 0x00D4u) - 1u);
    wr16(m, a4 + 0x00D4u, w);
    if ((int16_t)w >= 0)
        goto tail_A18;

    /* 0x1568A2 movea.l $D6(a4),a1 ; 0x1568A6 move.w $2(a1),d0 */
    a1 = rd32(m, a4 + 0x00D6u);
    r->d[0] = set_word(r->d[0], rd16(m, a1 + 2u));

    /* 0x1568AA move.w d0,-(a7) ; 0x1568AC pea $626200 ; 0x1568B2 jsr $150D78 */
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00626200u);
    push_long(m, r, 0x001568B8u);
    h_150D78(m, r);
    r->a[7] += 6u;                                   /* 0x1568B8 lea $6(a7),a7 */

    /* 0x1568BC addq.w #$4,a1 ; 0x1568BE tst.w (a1) ; 0x1568C0 bmi.w $1568D2 */
    a1 += 4u;
    if ((int16_t)rd16(m, a1) < 0) {
        r->a[1] = a1;

        /* 0x1568D2 move.w #$BBBB,-(a7) ; 0x1568D6 pea $626200 ;
         * 0x1568DC jsr $150D78 ; 0x1568E2 lea $6(a7),a7 */
        push_word(m, r, 0xBBBBu);
        push_long(m, r, 0x00626200u);
        push_long(m, r, 0x001568E2u);
        h_150D78(m, r);
        r->a[7] += 6u;

        /* 0x1568E6 subi.w #$1,$3790(a5) */
        wr16(m, a5 + 0x3790u,
             (uint16_t)(rd16(m, a5 + 0x3790u) - 1u));

        /* 0x1568EC jmp $3B96 : clr.l (a4) ; rts */
        wr32(m, a4, 0u);
        r->a[1] = a1;
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 0x00D6u, a1);                       /* 0x1568C4 move.l a1,$D6(a4) */
    wr16(m, a4 + 0x00D4u, rd16(m, a1));              /* 0x1568C8 move.w (a1),$D4(a4) */
    r->a[1] = a1;

tail_A18:
    /* 0x1568CC jmp $3AA6 : movea.l $18(a4),a0 ; jmp (a0) - an object-method
     * dispatch this file cannot follow. */
    r->a[0] = rd32(m, a4 + 0x18u);
    return -1;
}
