/* ROM 0x0C0400: alternate entry into the 0x0C03F0 object-motion builder, one
 * instruction past its "anim record is set" test: it re-seeds the object's X
 * velocity with the record's +0x26 word (the memory-indirect read of the long
 * at A4+0x9C) and then, unless the object's +0x86 word is negative, clears the
 * pending motion vector at +0xC2/+0xC6.
 *
 *   0C0400  ori.w #$6702,$4440(a2)
 *   0C0406  add.w d0,$a0(a4)          ; dY += D0.w (field at A4+0xA0)
 *   0C040A  move.w ([$9c,a4],$26),d0  ; D0.w = word (*(long*)(A4+0x9C)+0x26)
 *   0C0412  add.w d0,$a4(a4)          ; dX += D0.w (field at A4+0xA4)
 *   0C0416  tst.w $86(a4) ; bmi 0C0424
 *   0C041C  clr.l $c2(a4) ; clr.l $c6(a4)
 *   0C0424  rts
 *
 * The source operand is 68020 memory-indirect: the base displacement on A4
 * picks the anim-record pointer, the outer displacement 0x26 walks into it. */
#include "ea_auto.h"

int Ea_0C0400(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint16_t w;

    /* 0x0C0400 ori.w #$6702,$4440(a2) */
    w = (uint16_t)(rd16(m, a2 + 0x4440u) | 0x6702u);
    wr16(m, a2 + 0x4440u, w);

    /* 0x0C0406 add.w d0,$a0(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0);
    wr16(m, a4 + 0x00A0u, w);

    /* 0x0C040A move.w ([$9c,a4],$26),d0 - only the low word changes */
    d0 = set_word(d0, rd16(m, rd32(m, a4 + 0x009Cu) + 0x26u));

    /* 0x0C0412 add.w d0,$a4(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d0);
    wr16(m, a4 + 0x00A4u, w);

    /* 0x0C0416 tst.w $86(a4) ; 0x0C041A bmi.b 0x0C0424 */
    if ((int16_t)rd16(m, a4 + 0x0086u) >= 0) {
        wr32(m, a4 + 0x00C2u, 0u);                 /* 0x0C041C clr.l */
        wr32(m, a4 + 0x00C6u, 0u);                 /* 0x0C0420 clr.l */
    }

    r->d[0] = d0;                                  /* left in D0 by 0x0C040A */
    r->a[7] += 4u;                                 /* 0x0C0424 rts */
    return 0;
}
