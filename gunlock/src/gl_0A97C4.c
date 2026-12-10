/* ROM 0x0A97C4: Queue one of two palette fades during the stage transition. */
#include "gl_auto.h"

int Gl_0A97C4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t stage = rd16(m, 0x40F04Cu); /* 0x0A97C4 */
    if (stage >= 0x1E3u || stage < 0x1B1u) { /* 0x0A97CC / 0x0A97DC / 0x0A97E4 */
        r->a[7] += 4u; /* 0x0A97E8 */
        return 0;
    }

    int later = stage >= 0x1CFu; /* 0x0A97D0 / 0x0A97D8 */
    r->d[0] = set_word(r->d[0], 0x4884u); /* 0x0A97EA / 0x0A9800 */
    r->d[1] = 0x1Eu; /* 0x0A97EE / 0x0A9804 */
    r->d[2] = 0xCu; /* 0x0A97F0 / 0x0A9806 */
    r->a[0] = later ? 0x0A9A3Cu : 0x0A99FEu; /* 0x0A97F2 / 0x0A9808 */
    push_long(m, r, later ? 0x0A97FEu : 0x0A9814u); /* 0x0A97F8 / 0x0A980E */
    if (Gl_002CCA(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0A97FE / 0x0A9814 */
    return 0;
}
