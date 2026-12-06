#include "bb_auto.h"

/* ROM 0x0D9A22: clear the charge state and move in the facing direction.
 * Fixed: movem.l D5,-(a7) save/restore on the stack. */
int Bb_0D9A22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], speed = r->d[5];
    push_long(m, r, speed);                          /* 0x0D9A22 movem.l D5,-(a7) */
    if (rd8(m, a6 + 0x6Du) != 3u) {                  /* 0x0D9A26-0x0D9A2C */
        wr16(m, a6 + 0x6Eu, 0u);                     /* 0x0D9A2E */
        wr8(m, a6 + 0x70u, 0u);                      /* 0x0D9A32 */
        wr8(m, a6 + 0x71u, rd8(m, a6 + 0x71u) & 0xFEu); /* 0x0D9A36 */
        uint32_t x = rd32(m, a6 + 6u);
        if (rd8(m, a6 + 0x66u) == 0u) {              /* 0x0D9A3C-0x0D9A40 */
            wr32(m, a6 + 6u, x + speed);             /* 0x0D9A42 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & 0xFEu); /* 0x0D9A46-0x0D9A4C */
        } else {
            wr32(m, a6 + 6u, x - speed);             /* 0x0D9A4E */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 1u); /* 0x0D9A52 */
        }
    }
    r->a[7] += 8u;                                   /* 0x0D9A58 movem.l (a7)+,D5; 0x0D9A5C rts */
    return 0;
}
