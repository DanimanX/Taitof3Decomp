/* ROM 0x0C0B52: choose an attack based on height, distance and facing */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Bb_0C0B52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], player = r->a[0];
    uint16_t dy = rd16(m, enemy + 0xAu) - rd16(m, player + 0xAu); /* 0x0C0B52-0x0C0B56 */
    if (dy & 0x8000u)
        dy = (uint16_t)-dy;                            /* 0x0C0B5A-0x0C0B5C */
    r->d[1] = low_word(r->d[1], dy);
    if (dy <= 0x20u) {                                 /* 0x0C0B5E-0x0C0B62 */
        int16_t dx = (int16_t)(rd16(m, enemy + 6u) - rd16(m, player + 6u)); /* 0x0C0B64-0x0C0B68 */
        r->d[2] = low_word(r->d[2], (uint16_t)dx);
        if (rd8(m, enemy + 0x60u) ? (dx >= 0 && dx <= 0x78) : (dx < 0 && dx >= -0x78)) {
            /* 0x0C0B6C-0x0C0B9C */
            if (dy) {
                wr8(m, enemy + 0x61u, 1);              /* 0x0C0B80 / 0x0C0B96 */
            } else if (!(rd8(m, enemy + 0x68u) & 4u)) { /* 0x0C0B9E-0x0C0BA4 */
                wr8(m, enemy + 0x61u, 2);              /* 0x0C0BA6 */
                wr8(m, enemy + 0x6Bu, 1);              /* 0x0C0BAC */
            }
        }
    }
    r->a[7] += 4u;                                    /* 0x0C0B86 / 0x0C0B9C / 0x0C0BB2 */
    return 0;
}
