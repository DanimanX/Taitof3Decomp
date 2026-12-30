/* ROM 0x0011EC: TRAP #8 handler; set wake/wait bitmasks in task tables A5-0x29AC and A5-0x292C for target tasks in stack arg SP+8. */
#include "pb_auto.h"

int Pb_0011EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d2w;
    uint32_t d0, d1, d2;
    uint32_t a3, a4;

    r->sr |= 0x0700u;                                   /* 0x0011EC ori.w #$700, sr */

    r->a[7] = save_sp;                                  /* 0x0011F0 movem.l d0-d2/a3-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    d2w = rd16(m, a5 - 0x29BAu);                        /* 0x0011F4 move.w -$29ba(a5), d2 */
    if (d2w <= 0x000Fu) {                               /* 0x0011F8..0x0011FC cmpi.w #$f, d2 ; bhi $123c */
        d0 = rd32(m, save_sp + 0x1Cu);                  /* 0x001200 move.l $1c(a7), d0 */
        d0 &= ~(1u << (d2w & 31u));                     /* 0x001204 bclr d2, d0 */
        d1 = (1u << (d2w & 31u)) | 0x40000000u;         /* 0x001206..0x00120A clr.l d1 ; bset d2, d1 ; bset #$1e, d1 */
        a3 = a5 - 0x292Cu;                              /* 0x00120E lea.l -$292c(a5), a3 */
        a4 = a5 - 0x29ACu;                              /* 0x001212 lea.l -$29ac(a5), a4 */

        for (;;) {                                      /* 0x001216..0x00123A */
            uint32_t carry = d0 & 1u;
            d0 >>= 1;                                   /* 0x001216 lsr.l #$1, d0 */
            if (carry != 0u) {                          /* 0x001218 bcs.b $121e */
                d2 = rd32(m, a4);                       /* 0x00121E move.l (a4), d2 */
                if ((d2 & 0x40000000u) == 0u) {         /* 0x001220..0x001224 btst #$1e, d2 ; bne $122c */
                    d2 &= 0x20000000u;                  /* 0x001226 andi.l #$20000000, d2 */
                }
                d2 |= d1;                               /* 0x00122C or.l d1, d2 */
                wr32(m, a4, d2);                        /* 0x00122E move.l d2, (a4) */
                wr16(m, a3, (uint16_t)(rd16(m, a3) | (uint16_t)d1)); /* 0x001230..0x001234 */
            } else if (d0 == 0u) {                      /* 0x00121A beq.b $123c */
                break;
            }
            a3 += 2u;                                   /* 0x001236 addq.w #$2, a3 */
            a4 += 4u;                                   /* 0x001238 addq.l #$4, a4 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x00123C movem.l (a7)+, d0-d2/a3-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->sr = rd16(m, sp);                                /* 0x001240 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
