/* ROM 0x0EA8F6: reset the eight sound channel levels to 0x60. */
#include "bb_auto.h"

int Bb_0EA8F6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] - 0x7E7Eu;              /* 0x0EA8F6 lea */
    r->d[7] = 7u;                             /* 0x0EA8FA moveq */
    do {
        wr16(m, r->a[0], 0x60u);              /* 0x0EA8FC move.w #$60,(a0)+ */
        r->a[0] += 2u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x0EA900 dbra */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u;                            /* 0x0EA904 rts */
    return 0;
}
