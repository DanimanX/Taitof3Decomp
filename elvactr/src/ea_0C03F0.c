/* ROM 0x0C03F0: state 0 of the player-object motion dispatcher 0x0C03CC.
 * When the enable word +0x80 is nonzero, the signed speed pair at
 * (rd32(A4+0x9C))+0x22 / +0x26 is added into the word accumulators +0xA0 /
 * +0xA4 (the +0x22 speed is negated first when the direction word +0x6A is
 * nonzero). When +0x86 is not negative, the two longs +0xC2 / +0xC6 are
 * cleared. */
#include "ea_auto.h"

int Ea_0C03F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t v;

    if (rd16(m, a4 + 0x0080u) != 0) {                /* 0x0C03F0 tst.w $80(a4) ; beq 0C0416 */
        uint32_t tbl = rd32(m, a4 + 0x009Cu);        /* 0x0C03F6 ([$9c,a4],$22),D0 */
        v = rd16(m, tbl + 0x0022u);
        if (rd16(m, a4 + 0x006Au) != 0)              /* 0x0C03FE tst.w $6a(a4) ; beq 0C0406 */
            v = (uint16_t)(0u - (uint32_t)v);        /* 0x0C0404 neg.w D0 */
        d0 = (uint32_t)v;                            /* move.w clears the high word */
        wr16(m, a4 + 0x00A0u,
             (uint16_t)(rd16(m, a4 + 0x00A0u) + v)); /* 0x0C0406 add.w D0,$a0(a4) */
        tbl = rd32(m, a4 + 0x009Cu);                 /* 0x0C040A ([$9c,a4],$26),D0 */
        v = rd16(m, tbl + 0x0026u);
        d0 = (uint32_t)v;                            /* this move.w also overwrites D0 */
        wr16(m, a4 + 0x00A4u,
             (uint16_t)(rd16(m, a4 + 0x00A4u) + v)); /* 0x0C0412 add.w D0,$a4(a4) */
    }
    if ((rd16(m, a4 + 0x0086u) & 0x8000u) == 0) {    /* 0x0C0416 tst.w $86(a4) ; bmi 0C0424 */
        wr32(m, a4 + 0x00C2u, 0u);                   /* 0x0C041C clr.l $c2(a4) */
        wr32(m, a4 + 0x00C6u, 0u);                   /* 0x0C0420 clr.l $c6(a4) */
    }

    r->d[0] = d0;
    r->a[7] = sp + 4u;                               /* 0x0C0424 rts */
    return 0;
}
