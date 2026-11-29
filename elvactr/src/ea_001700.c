/* ROM 0x001700: TRAP #10 handler. Clears the caller's slot bit out of the
 * 0x400300 long of every task named by the 32-bit mask argument (8(SP)); when
 * that long's low word becomes zero it also clears the 0x40(A4) long and
 * replaces the record with (slot<<16). Walks one long per mask bit.
 *
 *   001700  ori.w #$700,sr ; movem.l {D0 D1 D2 A4},-(SP)
 *   001708  d2.w = A5-0x7D0E (caller slot) ; bhi skip if > 0xF
 *   001714  d0 = long 8(SP) ; bclr.b d2,d0 ; a4 = A5-0x7D00
 *   00171E  lsr.l #1,d0 ; bcs process ; beq done ; else advance
 *   001726  process: d1 = long(A4) ; btst.b #30,d1 ; beq advance
 *           bclr.b d2,d1 ; beq advance (bit was 0)
 *           tst.w d1 ; bne store
 *           btst.b #29,d1 ; beq no-clear ; clr.l $40(A4)
 *           d1 = (d2.b swap) ; store: long(A4) = d1
 *   001748  a4 += 4 ; bra 0x171E
 *   00174C  movem.l (SP)+ ; rte
 *
 * All registers are restored; the two tables are the only outputs. */
#include "ea_auto.h"

int Ea_001700(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a4 = r->a[4];
    uint16_t slot;

    /* 0x001700 movem.l d0-d2/a4,-(a7) */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a4);

    /* 0x001708..0x001710 */
    slot = rd16(m, a5 - 0x7D0Eu);
    d2 = (d2 & 0xFFFF0000u) | slot;
    if (slot <= 0x000Fu) {
        /* 0x001714..0x00171A */
        d0 = rd32(m, sp + 8u);                    /* 0x18(a7) after the movem */
        d0 &= ~(1u << (d2 & 31u));                /* bclr.b d2,d0 */
        a4 = a5 - 0x7D00u;

        /* 0x00171E loop */
        for (;;) {
            uint32_t carry = d0 & 1u;
            d0 >>= 1;
            if (carry) {
                uint32_t bit = (d2 & 31u);
                d1 = rd32(m, a4);                 /* 0x001726 */
                if ((d1 & 0x40000000u) != 0u) {   /* 0x001728 btst.b #$1e */
                    uint32_t was = (d1 >> bit) & 1u;
                    d1 &= ~(1u << bit);           /* 0x00172E bclr.b d2,d1 */
                    if (was == 0u)                /* 0x001730 beq advance */
                        goto advance;
                    if ((uint16_t)d1 != 0u) {     /* 0x001732 tst.w */
                        /* 0x001746 store */
                    } else if ((d1 & 0x20000000u) != 0u) {
                        wr32(m, a4 + 0x40u, 0u);  /* 0x00173C clr.l $40(A4) */
                        d1 = 0u;                  /* 0x001740 moveq #0 */
                        d1 = (d1 & 0xFFFFFF00u) | (d2 & 0xFFu); /* move.b d2,d1 */
                        d1 = (d1 << 16) | (d1 >> 16);          /* swap */
                    } else {
                        d1 = 0u;                  /* 0x001740 */
                        d1 = (d1 & 0xFFFFFF00u) | (d2 & 0xFFu);
                        d1 = (d1 << 16) | (d1 >> 16);
                    }
                    wr32(m, a4, d1);              /* 0x001746 */
                }
            } else if (d0 == 0u) {
                break;                             /* 0x001722 beq done */
            }
advance:
            a4 += 4u;                              /* 0x001748 */
        }
    }

    /* 0x00174C movem.l (a7)+ ; 0x001750 rte */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->d[2] = rd32(m, sp - 8u);
    r->a[4] = rd32(m, sp - 4u);
    r->a[7] = sp + 8u;
    return 0;
}
