/* ROM 0x00DCA4, 0x00DCC8: reaction to a hit (A2+0x58 of the table at 0x00CD98), numbers 0x21 and 0x22: only the start speeds; the shared part is 0x00DD88. */
#include "kk_auto.h"

int Kk_00DCA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00DCC8u: goto L_00DCC8;
    default: goto L_00DCA4;
    }
L_00DCA4:
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x00DCA4 move.l #$40000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFF800u);                                  /* 0x00DCAC move.l #$fffff800, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x18000u);                                     /* 0x00DCB4 move.l #$18000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFD000u);                                  /* 0x00DCBC..0x00DCC4 move.l #$ffffd000, $40(a2) ; bra.w $dd88 */
    r->pc = 0x00DD88u; return 0;
L_00DCC8:
    wr32(m, a2 + 0x08u, 0x10000u);                                     /* 0x00DCC8 move.l #$10000, $8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00DCD0 clr.l $38(a2) */
    wr32(m, a2 + 0x34u, 0x20000u);                                     /* 0x00DCD4 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x00DCDC move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x00DCE4..0x00DCEC move.l #$ffffc000, $40(a2) ; bra.w $dd88 */
    r->pc = 0x00DD88u; return 0;
}
