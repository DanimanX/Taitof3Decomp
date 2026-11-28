/* ROM 0x0C0426: refresh an object's motion vector. When the object's +0x80
 * word is clear or its +0x86 word is negative the whole setup is skipped;
 * otherwise it takes the (dX,dY) pair from the current anim record (a long at
 * *(A4+0x9C), fields +0x22/+0x26), mirrors dX when +0x6A is set, folds in the
 * pending sub-pixel carry (+0x48/+0x4A, low words cleared) while the state's
 * +0xC flag word has bit 0x400, then integrates both into the object's
 * position (+0xA0/+0xA4) after adding the fixed 0x2000 gravity term to dY.
 *
 *   0C0426  tst.w $80(a4) ; beq 0C0488
 *   0C042C  tst.w $86(a4) ; bmi 0C0488
 *   0C0432  clr.w $a2(a4) ; clr.w $a6(a4)
 *   0C043A  move.l ([$9c,a4],$22),$c2(a4) ; move.l ([$9c,a4],$26),$c6(a4)
 *   0C044E  tst.w $6a(a4) ; beq +4 ; neg.l $c2(a4)
 *   0C0458  move.l ([$ae,a4],$c),d0 ; andi.l #$400,d0 ; beq 0C0488
 *   0C0468  d0 = $48(a4) ; d1 = $4a(a4) ; clr.w d0 ; clr.w d1
 *           add.l d0,$c2(a4) ; add.l d1,$c6(a4)
 *           clr.l $42(a4) ; clr.w $48(a4) ; clr.w $4a(a4)
 *   0C0488  addi.l #$2000,$c6(a4)
 *           d0 = $c2(a4) ; add.l d0,$a0(a4)
 *           d0 = $c6(a4) ; add.l d0,$a4(a4)
 *   0C04A0  rts
 *
 * The two source operands are 68020 memory-indirect: base displacement on A4
 * picks a pointer, the outer displacement (+0x22/+0x26, +0xC) walks into it. */
#include "ea_auto.h"

int Ea_0C0426(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x0080u) == 0u)               /* 0x0C0426 tst.w / beq */
        goto l0488;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)        /* 0x0C042C tst.w / bmi */
        goto l0488;

    wr16(m, a4 + 0x00A2u, 0u);                     /* 0x0C0432 clr.w */
    wr16(m, a4 + 0x00A6u, 0u);                     /* 0x0C0436 clr.w */

    {                                              /* 0x0C043A, 0x0C0444 */
        uint32_t rec = rd32(m, a4 + 0x009Cu);
        wr32(m, a4 + 0x00C2u, rd32(m, rec + 0x22u));
        wr32(m, a4 + 0x00C6u, rd32(m, rec + 0x26u));
    }

    if (rd16(m, a4 + 0x006Au) != 0u)               /* 0x0C044E beq +4 */
        wr32(m, a4 + 0x00C2u, 0u - rd32(m, a4 + 0x00C2u)); /* 0x0C0454 neg.l */

    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x0Cu) & 0x400u; /* 0x0C0458..0x0C0460 */
    if (d0 != 0u) {                                /* 0x0C0466 beq */
        d0 = rd32(m, a4 + 0x0048u) & 0xFFFF0000u;  /* 0x0C0468/0x0C0470 clr.w */
        d1 = rd32(m, a4 + 0x004Au) & 0xFFFF0000u;  /* 0x0C046C/0x0C0472 clr.w */
        wr32(m, a4 + 0x00C2u, rd32(m, a4 + 0x00C2u) + d0); /* 0x0C0474 */
        wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + d1); /* 0x0C0478 */
        wr32(m, a4 + 0x0042u, 0u);                 /* 0x0C047C clr.l */
        wr16(m, a4 + 0x0048u, 0u);                 /* 0x0C0480 clr.w */
        wr16(m, a4 + 0x004Au, 0u);                 /* 0x0C0484 clr.w */
        r->d[1] = d1;
    }

l0488:
    wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + 0x2000u); /* 0x0C0488 */
    d0 = rd32(m, a4 + 0x00C2u);                    /* 0x0C0490 */
    wr32(m, a4 + 0x00A0u, rd32(m, a4 + 0x00A0u) + d0); /* 0x0C0494 */
    d0 = rd32(m, a4 + 0x00C6u);                    /* 0x0C0498 */
    wr32(m, a4 + 0x00A4u, rd32(m, a4 + 0x00A4u) + d0); /* 0x0C049C */

    r->d[0] = d0;                                  /* left in D0 by 0x0C0498 */
    r->a[7] += 4u;                                 /* 0x0C04A0 rts */
    return 0;
}
