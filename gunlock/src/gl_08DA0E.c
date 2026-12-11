/* ROM 0x08DA0E: Step the signed object counter and update its state at each limit. */
#include "gl_auto.h"

int Gl_08DA0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t state_addr = r->a[4] + 0x1ECu;
    uint32_t count_addr = r->a[4] + 0x1EEu;
    uint16_t state = rd16(m, state_addr);
    r->d[0] = set_word(r->d[0], state);        /* 0x08DA0E */
    if ((state & 1u) != 0u) {                 /* 0x08DA12..0x08DA16 */
        r->d[1] = set_word(r->d[1], 1u);       /* 0x08DA18 */
        if ((state & 2u) != 0u)               /* 0x08DA1C..0x08DA20 */
            r->d[1] = set_word(r->d[1], 0xFFFFu); /* 0x08DA22 */
        uint16_t count = (uint16_t)(rd16(m, count_addr) + r->d[1]);
        wr16(m, count_addr, count);           /* 0x08DA24 */
        if ((int16_t)count <= 0) {            /* 0x08DA28..0x08DA2C */
            wr16(m, count_addr, 0u);          /* 0x08DA38 */
            wr16(m, state_addr, 0u);          /* 0x08DA3C */
            /* 0x08DA42: rts. */
        } else if ((int16_t)count >= 0x38) {  /* 0x08DA2E..0x08DA34 */
            wr16(m, count_addr, 0x38u);       /* 0x08DA44 */
            wr16(m, state_addr, 2u);          /* 0x08DA4A */
            /* 0x08DA50: rts. */
        }
    }
    r->a[7] += 4u;                           /* 0x08DA36 */
    return 0;
}
