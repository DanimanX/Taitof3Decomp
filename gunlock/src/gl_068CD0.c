/* ROM 0x068CD0: scan the 32 slot records at 0x418A08 (stride 0x80) for one
 * with type word 8, not A4 itself and a pending flag word, then measure the
 * distance to it; on D1.w <= its threshold return 6 and set A4+0x6C = 1. */
#include "gl_auto.h"

int Gl_068CD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = 0x00418A08u;                        /* 0x068CD0 lea.l $418a08.l,a3 */
    uint16_t d7 = 0x001Fu;                            /* 0x068CD6 move.w #$1f,d7 */

    for (;;) {
        if (rd16(m, a3) == 8u                          /* 0x068CDA cmpi.w #$8,(a3) */
            && a3 != a4                                /* 0x068CE0 cmpa.l a3,a4 */
            && rd16(m, a3 + 0x60u) != 0u) {            /* 0x068CE4 tst.w $60(a3) */
            r->d[0] = rd32(m, a4 + 0x08u);             /* 0x068CEA move.l $8(a4),d0 */
            r->d[1] = rd32(m, a4 + 0x0Cu);             /* 0x068CEE move.l $c(a4),d1 */
            r->d[2] = rd32(m, a3 + 0x08u);             /* 0x068CF2 move.l $8(a3),d2 */
            r->d[3] = rd32(m, a3 + 0x0Cu);             /* 0x068CF6 move.l $c(a3),d3 */
            push_long(m, r, 0x00068D00u);              /* 0x068CFA jsr $b7b6.l */
            Gl_00B7B6(m, r);
            /* 0x068D00 cmp.w $62(a3),d1 ; 0x068D04 ble.b $68d12 */
            if ((int16_t)(uint16_t)r->d[1] <= (int16_t)rd16(m, a3 + 0x62u)) {
                wr16(m, a4 + 0x6Cu, 1u);               /* 0x068D12 (no capture reaches it yet, not counted) */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 6u; /* 0x068D18 (no capture reaches it yet, not counted) */
                break;
            }
        }
        a3 += 0x80u;                                   /* 0x068D06 adda.w #$80,a3 */
        if (--d7 == 0xFFFFu) {                         /* 0x068D0A dbra d7,$68cda */
            r->d[0] = 0u;                              /* 0x068D0E moveq #$0,d0 */
            break;
        }
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[3] = a3;
    r->a[7] += 4u;                                     /* rts */
    return 0;
}
