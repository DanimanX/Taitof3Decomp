/* ROM 0x0022CA: copy a null-terminated byte string from (A1)+ to -(A0), writing
 * each byte as a word (zero-extended via move.w d6,-(a0)). */
#include "kk_auto.h"

int Kk_0022CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d6 = r->d[6];
    uint8_t  b;

    /* 0x0022CA: move.b (a1)+, d6 */
    for (;;) {
        b = rd8(m, a1);
        a1 = (a1 + 1u) & 0xFFFFFFFFu;
        d6 = (d6 & 0xFFFFFF00u) | (uint32_t)b;
        r->d[6] = d6;
        r->a[1] = a1;

        /* 0x0022CC: beq.b $22D2 */
        if (b == 0u)
            break;

        /* 0x0022CE: move.w d6, -(a0) */
        a0 = (a0 - 2u) & 0xFFFFFFFFu;
        wr16(m, a0, (uint16_t)d6);
        r->a[0] = a0;

        /* 0x0022D0: bra.b $22CA */
    }

    /* 0x0022D2: rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
