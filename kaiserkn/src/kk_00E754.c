/* ROM 0x00E754: select fighter palette entry at 0x00E7A6 + A2[0x56]*0x40, set A2[0x12] = 0x3C/0x3E by A2[0x14] == 6, and tail-call Kk_0027FA. */
#include "kk_auto.h"

int Kk_00E754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = 0x0000E7A6u;                                     /* 0x00E754 lea.l $e7a6(pc),a0 */
    uint16_t d0w = rd16(m, a2 + 0x56u);                            /* 0x00E758 move.w $56(a2),d0 */

    while (d0w != 0u) {                                            /* 0x00E75C beq.b $e766 */
        a0 += 0x40u;                                               /* 0x00E75E lea.l $40(a0),a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00E762 subq.w #$1,d0 */
    }                                                              /* 0x00E764 bra.b $e75c */
    r->a[0] = a0;

    if (rd16(m, a2 + 0x14u) == 6u) {                               /* 0x00E766..0x00E76C cmpi.w #$6,$14(a2) ; bne.b $e77e */
        wr16(m, a2 + 0x12u, 0x003Cu);                              /* 0x00E76E move.w #$3c,$12(a2) */
        r->d[0] = 0x13C0001Fu;                                     /* 0x00E774 move.l #$13c0001f,d0 */
    } else {
        wr16(m, a2 + 0x12u, 0x003Eu);                              /* 0x00E77E move.w #$3e,$12(a2) */
        r->d[0] = 0x13E0001Fu;                                     /* 0x00E784 move.l #$13e0001f,d0 */
    }
    return Kk_0027FA(m, r);                                        /* 0x00E77A / 0x00E78A jmp $27fa.w */
}
