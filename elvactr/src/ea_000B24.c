/* ROM 0x000B24: 16.16 scroll/deadline catch-up for the timer at A5-0x7F5E.
 * While it is non-zero, the update runs with the interrupt mask raised (SR
 * bits 8-10 set): when the value is still above the A5-0x7F6E deadline the
 * frame counter A5-0x7F70 is consumed by one and the deadline absorbs the
 * difference over A5-0x7F5C, otherwise the deadline is simply decremented.
 * The mask is dropped again (SR &= 0xF0FF) before returning. */
#include "ea_auto.h"

int Ea_000B24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 - 0x7F5Eu));

    r->d[0] = d0;
    if ((uint16_t)d0 == 0u) {                      /* 0x000B28 beq.b $b52 */
        wr16(m, a5 - 0x7F70u,                      /* 0x000B52 subq.w #$1 */
             (uint16_t)(rd16(m, a5 - 0x7F70u) - 1u));
        r->a[7] = sp + 4u;                          /* 0x000B56 rts */
        return 0;
    }

    r->sr = (uint16_t)(r->sr | 0x0700u);           /* 0x000B2A ori.w #$700,sr */
    if ((int16_t)(uint16_t)d0 <= (int16_t)rd16(m, a5 - 0x7F6Eu)) { /* 0x000B2E ble */
        /* 0x000B48 sub.w d0,-$7f6e(a5) */
        wr16(m, a5 - 0x7F6Eu,
             (uint16_t)(rd16(m, a5 - 0x7F6Eu) - (uint16_t)d0));
    } else {
        wr16(m, a5 - 0x7F70u,                      /* 0x000B34 subq.w #$1 */
             (uint16_t)(rd16(m, a5 - 0x7F70u) - 1u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 - 0x7F5Cu)));
        d0 = set_word(d0, (uint16_t)~(uint16_t)d0);        /* 0x000B3C not.w d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x000B3E addi.w #$1 */
        /* 0x000B42 add.w d0,-$7f6e(a5) */
        wr16(m, a5 - 0x7F6Eu,
             (uint16_t)(rd16(m, a5 - 0x7F6Eu) + (uint16_t)d0));
        r->d[0] = d0;
    }

    r->sr = (uint16_t)(r->sr & 0xF0FFu);           /* 0x000B4C andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                              /* 0x000B56 rts */
    return 0;
}
