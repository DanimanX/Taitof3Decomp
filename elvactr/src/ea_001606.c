/* ROM 0x001606: TRAP #8 handler. Clears the tasks named by the 32-bit mask
 * argument (8(SP), the caller's own slot bit ignored) out of the per-slot
 * 0x400300 long table and ORs the caller's slot bit (plus bit 30) into the
 * 0x400380 word table, walking one table entry per mask bit.
 *
 *   001606  ori.w #$700,sr ; movem.l {D0 D1 D2 A3 A4},-(SP)
 *   00160E  d2.w = A5-0x7D0E (the caller's slot) ; bhi skip if > 0xF
 *   00161A  d0 = long 8(SP) ; bclr.b d2,d0
 *   001620  d1 = 0 ; bset.b d2,d1 ; bset.b #30,d1
 *   001628  a3 = A5-0x7C80 ; a4 = A5-0x7D00
 *   001630  lsr.l #1,d0 ; bcs process ; beq done ; else advance
 *   001638  process: d2 = long(A4) ; if !(d2&0x40000000) d2 &= 0x20000000
 *           d2 |= d1 -> (A4) ; word(A3) |= d1.w -> (A3)
 *   001650  a3 += 2 ; a4 += 4 ; bra 0x1630
 *   001656  movem.l (SP)+ ; rte (pops the 8-byte format-0 frame)
 *
 * All registers are restored, so only the two tables and the saved frame
 * change. */
#include "ea_auto.h"

int Ea_001606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t d3;
    uint16_t slot, w;

    /* 0x001606 movem.l d0-d2/a3-a4,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u, d0);
    wr32(m, sp - 16u, d1);
    wr32(m, sp - 12u, d2);
    wr32(m, sp - 8u, a3);
    wr32(m, sp - 4u, a4);

    /* 0x00160E..0x001616 */
    slot = rd16(m, a5 - 0x7D0Eu);
    d2 = (d2 & 0xFFFF0000u) | slot;
    if (slot <= 0x000Fu) {
        /* 0x00161A..0x001626 */
        d0 = rd32(m, sp + 8u);                    /* 0x1C(a7) after the movem */
        d0 &= ~(1u << (d2 & 31u));                /* bclr.b d2,d0 */
        d1 = 0u;
        d1 |= 1u << (d2 & 31u);                   /* bset.b d2,d1 */
        d1 |= 0x40000000u;                        /* bset.b #$1e,d1 */

        /* 0x001628/0x00162C */
        a3 = a5 - 0x7C80u;
        a4 = a5 - 0x7D00u;

        /* 0x001630 loop */
        for (;;) {
            uint32_t carry = d0 & 1u;
            d0 >>= 1;
            if (carry) {
                /* 0x001638..0x00164E */
                d3 = rd32(m, a4);
                if ((d3 & 0x40000000u) == 0u)     /* 0x00163A btst.b #$1e */
                    d3 &= 0x20000000u;            /* 0x001640 andi.l */
                d3 |= d1;                          /* 0x001646 or.l */
                wr32(m, a4, d3);                   /* 0x001648 */
                w = rd16(m, a3);                   /* 0x00164A move.w */
                w = (uint16_t)(w | (uint16_t)d1);  /* 0x00164C or.w */
                wr16(m, a3, w);                    /* 0x00164E */
            } else if (d0 == 0u) {
                break;                             /* 0x001634 beq done */
            }
            a3 += 2u;                              /* 0x001650 */
            a4 += 4u;                              /* 0x001652 */
        }
    }

    /* 0x001656 movem.l (a7)+,d0-d2/a3-a4 ; 0x00165A rte */
    r->d[0] = rd32(m, sp - 20u);
    r->d[1] = rd32(m, sp - 16u);
    r->d[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 8u;                             /* the rte pops the frame */
    return 0;
}
