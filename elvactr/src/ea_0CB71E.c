/* ROM 0x0CB71E: push up to six sprite records for the A5+0x1C4A page. The
 * page bits (>>3 & 0x1F) minus 4 index the pointer table at 0x0CB7A8; the
 * remaining room (0x400 - A5+0x1C5C - A5+0x1BCC) and each entry of the
 * 0x0CB790 window list minus the camera origin A5+0x1BC4 must stay inside the
 * CMP2 bound tables at 0x0CB718 / 0x0CB714. Every passing entry whose x fits
 * the on-screen window and while A5+0x1CFC slots remain is appended backwards
 * to the display list at A5+0x1D18 as
 *   { ptr, 0, 0, x, room, 0x000E, 0/1, 0 }. */
#include "ea_auto.h"

int Ea_0CB71E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d7;
    uint32_t a0, a1, a2;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x1C4Au));     /* 0x0CB71E move.w $1c4a(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 3));  /* 0x0CB722 lsr.w #$3,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x001Fu)); /* 0x0CB724 andi.w #$1f,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 4u));  /* 0x0CB728 subq.w #$4,d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 > 0x0004u) goto l_8e;             /* 0x0CB72A cmpi.w #$4 ; bhi.b */

    a1 = 0x000CB7A8u;                                  /* 0x0CB730 lea.l $cb7a8(pc),a1 */
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0CB734 */
    d1 = set_word(r->d[1], 0x0400u);                   /* 0x0CB738 move.w #$400,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1C5Cu))); /* 0x0CB73C */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BCCu))); /* 0x0CB740 */
    r->d[1] = d1;
    /* 0x0CB744 cmp2.w $cb718(pc),d1 ; 0x0CB74A bcs.b $cb78e */
    if ((uint16_t)d1 < 0x013Fu || (uint16_t)d1 > 0xFFD1u) goto l_8e;

    a2 = 0x000CB790u;                                  /* 0x0CB74C lea.l $cb790(pc),a2 */
    d2 = 0u;                                           /* 0x0CB750 moveq #$0,d2 */
    d7 = 5u;                                           /* 0x0CB752 moveq #$5,d7 */
    r->d[7] = d7;
    for (;;) {
        d0 = set_word(d0, rd16(m, a2));                /* 0x0CB754 move.w (a2)+,d0 */
        a2 += 2u;
        r->a[2] = a2;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x0CB756 */
        r->d[0] = d0;
        /* 0x0CB75A cmp2.w $cb714(pc),d0 ; 0x0CB760 bcs.b $cb786 */
        if ((uint16_t)d0 < 0x00E7u || (uint16_t)d0 > 0xFFD1u) goto l_86;
        if (rd16(m, a5 + 0x1CFCu) == 0u) goto l_86;    /* 0x0CB762 tst.w ; beq.b */
        a0 = rd32(m, a5 + 0x1D18u);                    /* 0x0CB768 movea.l $1d18(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                     /* 0x0CB76C clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);           /* 0x0CB76E move.w d2,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x000Eu);                /* 0x0CB770 move.w #$e,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);           /* 0x0CB774 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);           /* 0x0CB776 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                     /* 0x0CB778 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                     /* 0x0CB77A clr.w -(a0) */
        a0 -= 4u; wr32(m, a0, a1);                     /* 0x0CB77C move.l a1,-(a0) */
        /* 0x0CB77E subq.w #$1,$1cfc(a5) ; 0x0CB782 move.l a0,$1d18(a5) */
        wr16(m, a5 + 0x1CFCu, (uint16_t)(rd16(m, a5 + 0x1CFCu) - 1u));
        wr32(m, a5 + 0x1D18u, a0);
        r->a[0] = a0;
l_86:
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 ^ 1u)); /* 0x0CB786 eori.w #$1,d2 */
        r->d[2] = d2;
        d7 = (uint16_t)(d7 - 1u);                      /* 0x0CB78A dbra d7,$cb754 */
        if ((uint16_t)d7 == 0xFFFFu) break;
    }
    r->d[7] = set_word(r->d[7], (uint16_t)d7);

l_8e:
    r->a[7] += 4u;                                     /* 0x0CB78E rts */
    return 0;
}
