/* ROM 0x0188D2: fighter action loop; if A2+0x5E != 0 clears A2+0x5E/0x34/0x38 and jumps to 0x0183D4, else sets velocity (0x20000,-0x1800 or negated per A2+0xC bit 0) when A2+0x38 == 0 and A4+6 != 0, then calls 0x0066DE.
 * ROM 0x0188DA: Ghidra's separate entry for the displacement word of tst.l $38(a2) at 0x0188D8 (mid-instruction, covered by this translation). */
#include "kk_auto.h"

int Kk_0188D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];

    if (r->pc == 0x00018908u) goto L_0188D2;                       /* 0x018908 bra.b $188d2 (after the yield) */
L_0188D2:
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x0188D2..0x0188D6 tst.w $5e(a2) ; bne.b $1890a */
        wr16(m, a2 + 0x5Eu, 0x0000u);                              /* 0x01890A clr.w $5e(a2) */
        wr32(m, a2 + 0x34u, 0x00000000u);                          /* 0x01890E clr.l $34(a2) */
        wr32(m, a2 + 0x38u, 0x00000000u);                          /* 0x018912 clr.l $38(a2) */
        r->pc = 0x000183D4u;                                       /* 0x018916 bra.w $183d4 */
        return 0;
    }

    if (rd32(m, a2 + 0x38u) == 0u && rd8(m, a4 + 6u) != 0u) {      /* 0x0188D8..0x0188E2 */
        uint32_t vx = 0x00020000u;                                 /* 0x0188E4 move.l #$20000, $34(a2) */
        uint32_t vy = 0xFFFFE800u;                                 /* 0x0188EC move.l #$ffffe800, $38(a2) */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x0188F4..0x0188FA btst.b #$0, $c(a2) ; beq.b $18904 */
            vx = 0u - vx;                                          /* 0x0188FC neg.l $34(a2) */
            vy = 0u - vy;                                          /* 0x018900 neg.l $38(a2) */
        }
        wr32(m, a2 + 0x34u, vx);
        wr32(m, a2 + 0x38u, vy);
    }

    push_long(m, r, 0x00018908u);                                  /* 0x018904 jsr $66de.w */
    r->pc = 0x000066DEu;
    return 0;
}
