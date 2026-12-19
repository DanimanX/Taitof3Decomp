/* ROM 0x0028F6: increment a 16-bit counter at A5-0x490, wrapping to 1 when it
 * reaches zero, then store the result into the word at A1+4. */
#include "kk_auto.h"

int Kk_0028F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint16_t v;

    /* 0x0028F6  addq.w #$1, -$490(a5) */
    v = (uint16_t)(rd16(m, a5 - 0x0490u) + 1u);
    wr16(m, a5 - 0x0490u, v);

    /* 0x0028FA  bne.b $2902 — branch taken when v != 0 (i.e. old value != 0xFFFF) */
    if (v != 0)
        goto skip;

    /* 0x0028FC  move.w #$1, -$490(a5) — wrap to 1 */
    v = 1;
    wr16(m, a5 - 0x0490u, v);

skip:
    /* 0x002902  move.w -$490(a5), $4(a1) */
    wr16(m, a1 + 4u, v);

    /* 0x002908  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
