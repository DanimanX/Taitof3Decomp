/* ROM 0x002838: deduct credits (D0.w) from pending count A5-0x241E and decrement A5-0x2420 if needed, then unmask interrupts. */
#include "pb_auto.h"

int Pb_002838(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0 = (uint16_t)r->d[0];

    /* 0x002838 btst.l d3, d0 (flags overwritten by cmp.w below) */
    if ((int16_t)d0 > (int16_t)rd16(m, a5 - 0x241Eu)) { /* 0x00283A..0x00283E cmp.w -$241e(a5), d0 ; ble.b $2854 */
        wr16(m, a5 - 0x2420u, (uint16_t)(rd16(m, a5 - 0x2420u) - 1u)); /* 0x002840 subq.w #$1, -$2420(a5) */
        d0 = (uint16_t)(d0 - rd16(m, a5 - 0x240Cu));    /* 0x002844 sub.w -$240c(a5), d0 */
        d0 = (uint16_t)(~d0);                            /* 0x002848 not.w d0 */
        d0 = (uint16_t)(d0 + 1u);                        /* 0x00284A addi.w #$1, d0 */
        wr16(m, a5 - 0x241Eu, (uint16_t)(rd16(m, a5 - 0x241Eu) + d0)); /* 0x00284E add.w d0, -$241e(a5) */
        r->d[0] = set_word(r->d[0], d0);
    } else {
        wr16(m, a5 - 0x241Eu, (uint16_t)(rd16(m, a5 - 0x241Eu) - d0)); /* 0x002854 sub.w d0, -$241e(a5) */
    }

    r->sr &= 0xF0FFu;                                    /* 0x002858 andi.w #$f0ff, sr */
    r->a[7] = sp + 4u;                                   /* 0x00285C..0x002862 bra.b $2862 ; rts */
    return 0;
}
