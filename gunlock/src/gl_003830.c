/* ROM 0x003830: coin meter 2 pulse driver; pulses bit 5 of -$5D87(A5) high for 3 frames then low for 3 frames per count in -$5D6B(A5). */
#include "gl_auto.h"

int Gl_003830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x5D6Bu) != 0u) {           /* 0x003830..0x003834 */
        if (rd8(m, a5 - 0x5D67u) == 0u) {       /* 0x003836..0x00383A */
            uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D63u) + 1u); /* 0x00383C */
            wr8(m, a5 - 0x5D63u, t);
            if (t != 4u) {                      /* 0x003840..0x003846 */
                wr8(m, a5 - 0x5D87u, rd8(m, a5 - 0x5D87u) | (1u << 5)); /* 0x003848 */
                goto done;
            }
            wr8(m, a5 - 0x5D67u, 1u);           /* 0x003850 */
            wr8(m, a5 - 0x5D63u, 0u);           /* 0x003856 */
        }
        {
            uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D63u) + 1u); /* 0x00385A */
            wr8(m, a5 - 0x5D63u, t);
            if (t != 4u) {                      /* 0x00385E..0x003864 */
                wr8(m, a5 - 0x5D87u, rd8(m, a5 - 0x5D87u) & (uint8_t)~(1u << 5)); /* 0x003866 */
                goto done;
            }
            wr8(m, a5 - 0x5D67u, 0u);           /* 0x00386E */
            wr8(m, a5 - 0x5D63u, 0u);           /* 0x003872 */
            wr8(m, a5 - 0x5D6Bu, (uint8_t)(rd8(m, a5 - 0x5D6Bu) - 1u)); /* 0x003876 */
        }
    }

done:
    r->a[7] += 4u;                              /* 0x00387A rts */
    return 0;
}
