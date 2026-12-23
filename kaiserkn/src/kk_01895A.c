/* ROM 0x01895A: play sound D0.w via 0x007C16, restore D0 from stack, set animation 0x34 (if A2+0x34 == 0) or 0x3E, and tail-jump to 0x005CA8. */
#include "kk_auto.h"

int Kk_01895A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00018960u);                                  /* 0x01895A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x018960 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x018964..0x018968 tst.l $34(a2) ; bne.b $18974 */
        wr16(m, a2 + 0x5Au, 0x0034u);                              /* 0x01896A move.w #$34, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x003Eu);                              /* 0x018974 move.w #$3e, $5a(a2) */
    }

    /* 0x018970 / 0x01897A jmp $5ca8.w */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x005CA8..0x005CAE btst.b #$7, $0(a2) ; beq.w $5b6e */
        return Kk_005B7A(m, r);                                    /* 0x005B6E moveq #$4, d7 ; bra.b $5b7c */
    }

    return Kk_005CB4(m, r);                                        /* 0x005CB2 bra.b $5cd6, where 0x005CB4 goes with this bit set too */
}
