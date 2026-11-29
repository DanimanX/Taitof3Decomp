/* ROM 0x0C9A24: derive a scroll/segment index from the word at A5+0x1BC4:
 * when it is >= -0x480, D0.w = (w + 0x340) >> 3 arithmetic, stored to
 * A5-0x7F12; otherwise that word is cleared. A5-0x7F0E is always cleared. */
#include "ea_auto.h"

int Ea_0C9A24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w = rd16(m, a5 + 0x1BC4u);             /* 0x0C9A24 cmpi.w #$fb80 */

    if ((int16_t)w < (int16_t)0xFB80) {             /* 0x0C9A2A blt 0x0c9a40 */
        wr16(m, a5 - 0x7F12u, 0u);                  /* 0x0C9A40 clr.w */
        wr16(m, a5 - 0x7F0Eu, 0u);                  /* 0x0C9A44 clr.w */
        r->a[7] += 4u;                              /* 0x0C9A48 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], w);                 /* 0x0C9A2C move.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0xFCC0u)); /* 0x0C9A30 */
    /* 0x0C9A34 asr.w #3,d0 — arithmetic on the low word */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 3));
    wr16(m, a5 - 0x7F12u, (uint16_t)r->d[0]);       /* 0x0C9A36 */
    wr16(m, a5 - 0x7F0Eu, 0u);                      /* 0x0C9A3A clr.w */
    r->a[7] += 4u;                                  /* 0x0C9A3E rts */
    return 0;
}
