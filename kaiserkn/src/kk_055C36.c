/* ROM 0x055C36: set D6 to 1 if bit 6 of the word at A5+0x6316 is set, else 0 */
#include "kk_auto.h"

int Kk_055C36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x055C36: clr.b d6 */
    r->d[6] &= 0xFFFFFF00u;

    /* 0x055C38: btst.b #$6, $6316(a5) */
    {
        uint8_t val = rd8(m, a5 + 0x6316u);
        /* 0x055C3E: beq.b $55C44 — branch if bit 6 is clear */
        if (val & 0x40) {
            /* 0x055C40: move.b #$FF, d6 */
            r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0xFFu;
        }
        /* 0x055C44: rts */
    }

    r->a[7] += 4u;
    return 0;
}
