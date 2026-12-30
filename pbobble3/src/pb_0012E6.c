/* ROM 0x0012E6: TRAP #10 handler; clear waiting task bit for current task across masked target task slots. */
#include "pb_auto.h"

int Pb_0012E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint16_t d2w;
    uint32_t d0;
    uint32_t a4;

    r->sr |= 0x0700u;                           /* 0x0012E6 ori.w #$700, sr */

    r->a[7] = save_sp;                          /* 0x0012EA movem.l d0-d2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[4]);

    d2w = rd16(m, a5 - 0x29BAu);                /* 0x0012EE move.w -$29ba(a5), d2 */
    if (d2w <= 0x000Fu) {                       /* 0x0012F2..0x0012F6 cmpi.w #$f, d2 ; bhi.w $1332 */
        d0 = rd32(m, save_sp + 0x18u);          /* 0x0012FA move.l $18(a7), d0 */
        d0 &= ~(1u << (d2w & 31u));             /* 0x0012FE bclr d2, d0 */
        a4 = a5 - 0x29ACu;                      /* 0x001300 lea.l -$29ac(a5), a4 */

        for (;;) {
            uint32_t carry = d0 & 1u;           /* 0x001304 lsr.l #$1, d0 */
            d0 >>= 1;
            if (carry != 0u) {                  /* 0x001306 bcs.b $130c */
                uint32_t d1 = rd32(m, a4);      /* 0x00130C move.l (a4), d1 */
                if ((d1 & 0x40000000u) != 0u) { /* 0x00130E..0x001312 btst #$1e, d1 ; beq.b $132e */
                    uint32_t bit = 1u << (d2w & 31u);
                    uint32_t was_set = d1 & bit;
                    d1 &= ~bit;                 /* 0x001314 bclr d2, d1 */
                    if (was_set != 0u) {        /* 0x001316 beq.b $132e */
                        if ((uint16_t)d1 == 0u) { /* 0x001318..0x00131A tst.w d1 ; bne.b $132c */
                            if ((d1 & 0x20000000u) != 0u) { /* 0x00131C..0x001320 btst #$1d, d1 ; beq.b $1326 */
                                wr32(m, a4 + 0x40u, 0u); /* 0x001322 clr.l $40(a4) */
                            }
                            d1 = (uint32_t)(uint8_t)d2w << 16; /* 0x001326..0x00132A moveq #0, d1 ; move.b d2, d1 ; swap d1 */
                        }
                        wr32(m, a4, d1);        /* 0x00132C move.l d1, (a4) */
                    }
                }
            } else if (d0 == 0u) {              /* 0x001308 beq.b $1332 */
                break;
            }
            a4 += 4u;                           /* 0x00132E..0x001330 addq.l #$4, a4 ; bra.b $1304 */
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x001332 movem.l (a7)+, d0-d2/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[4] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);                        /* 0x001336 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
