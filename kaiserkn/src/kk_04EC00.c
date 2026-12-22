/* ROM 0x04EC00: advance walker object X position (A2+4) by +/-0x9000 (or +/-0xD000 if type == 0x0DC4). */
#include "kk_auto.h"

int Kk_04EC00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    if (rd16(m, rd32(m, a2 - 8u) + 4u) == 0x0DC4u) {              /* 0x04EC00..0x04EC0A cmpi.w #$dc4,([$fff8,a2],$4) ; beq */
        d0 = 0x0000D000u;                                          /* 0x04EC14 move.l #$d000,d0 */
    } else {
        d0 = 0x00009000u;                                          /* 0x04EC0C move.l #$9000,d0 ; 0x04EC12 bra.b $4ec1a */
    }
    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* 0x04EC1A..0x04EC1E tst.b $a(a2) ; beq */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x04EC20 neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d0);                       /* 0x04EC22 add.l d0,$4(a2) */
    r->a[7] += 4u;                                                 /* 0x04EC26 rts */
    return 0;
}
