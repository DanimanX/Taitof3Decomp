/* ROM 0x00132E: advance A4 in task table A5-0x29AC, scan remaining D0 mask bits via 0x001304 loop to clear task D2 bits, pop D0-D2/A4, and rte. */
#include "pb_auto.h"

int Pb_00132E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t a4 = r->a[4];

    for (;;) {
        uint32_t carry;

        a4 += 4u;                                   /* 0x00132E..0x001330 addq.l #$4, a4 ; bra.b $1304 */
        carry = d0 & 1u;                            /* 0x001304 lsr.l #$1, d0 */
        d0 >>= 1;
        if (carry != 0u) {                          /* 0x001306 bcs.b $130c */
            uint32_t d1 = rd32(m, a4);              /* 0x00130C move.l (a4), d1 */
            if ((d1 & 0x40000000u) != 0u) {         /* 0x00130E..0x001312 btst #$1e, d1 ; beq.b $132e */
                uint32_t bit = 1u << (d2 & 31u);
                uint32_t was_set = d1 & bit;
                d1 &= ~bit;                         /* 0x001314 bclr d2, d1 */
                if (was_set != 0u) {                /* 0x001316 beq.b $132e */
                    if ((uint16_t)d1 == 0u) {       /* 0x001318..0x00131A tst.w d1 ; bne.b $132c */
                        if ((d1 & 0x20000000u) != 0u) { /* 0x00131C..0x001320 btst #$1d, d1 ; beq.b $1326 */
                            wr32(m, a4 + 0x40u, 0u); /* 0x001322 clr.l $40(a4) */
                        }
                        d1 = (uint32_t)(uint8_t)d2 << 16; /* 0x001326..0x00132A moveq #0, d1 ; move.b d2, d1 ; swap d1 */
                    }
                    wr32(m, a4, d1);                /* 0x00132C move.l d1, (a4) */
                }
            }
        } else if (d0 == 0u) {                      /* 0x001308 beq.b $1332 */
            break;
        }
        /* 0x00130A bra.b $132e */
    }

    r->d[0] = rd32(m, sp + 0u);                     /* 0x001332 movem.l (a7)+, d0-d2/a4 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[4] = rd32(m, sp + 12u);
    r->sr = rd16(m, sp + 16u);                      /* 0x001336 rte */
    r->pc = rd32(m, sp + 18u);
    r->a[7] = sp + 24u;
    return 0;
}
