/* ROM 0x012A46: reset hit/stage counters at A5-0x4732..A5-0x4728 and halve A5-0x472A and A5-0x4730 */
#include "gl_auto.h"

int Gl_012A46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, r->d[0]);                          /* 0x012A46 move.l d0, -(a7) */
    wr16(m, a5 - 0x472Cu, 0u);                         /* 0x012A48 clr.w -$472c(a5) */
    wr16(m, a5 - 0x4728u, 0u);                         /* 0x012A4C clr.w -$4728(a5) */
    wr16(m, a5 - 0x4732u, 0u);                         /* 0x012A50 clr.w -$4732(a5) */
    wr16(m, a5 - 0x472Eu, 0u);                         /* 0x012A54 clr.w -$472e(a5) */

    d0 = rd16(m, a5 - 0x472Au);                        /* 0x012A58 move.w -$472a(a5), d0 */
    if (d0 != 0u) {                                    /* 0x012A5C beq.b $12a66 */
        d0 = (uint16_t)((uint16_t)(d0 - 1u) >> 1);     /* 0x012A5E..0x012A60 subq.w #1, d0 ; lsr.w #1, d0 */
        wr16(m, a5 - 0x472Au, d0);                     /* 0x012A62 move.w d0, -$472a(a5) */
    }

    d0 = rd16(m, a5 - 0x4730u);                        /* 0x012A66 move.w -$4730(a5), d0 */
    if (d0 != 0u) {                                    /* 0x012A6A (no capture reaches it yet, not counted) */
        d0 = (uint16_t)((uint16_t)(d0 - 1u) >> 1);     /* 0x012A6C..0x012A6E (no capture reaches it yet, not counted) */
        wr16(m, a5 - 0x4730u, d0);                     /* 0x012A70 (no capture reaches it yet, not counted) */
    }

    r->d[0] = rd32(m, r->a[7]);                        /* 0x012A74 move.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x012A76 rts */
    return 0;
}
