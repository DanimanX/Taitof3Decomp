/* ROM 0x0037E4: coin meter 1 pulse driver; pulses bit 4 of -$5D87(A5) high for 3 frames then low for 3 frames per count in -$5D6C(A5). */
#include "gl_auto.h"

int Gl_0037E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x5D6Cu) != 0u) {           /* 0x0037E4..0x0037E8 */
        if (rd8(m, a5 - 0x5D68u) == 0u) {       /* 0x0037EA..0x0037EE */
            uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D64u) + 1u); /* 0x0037F0 */
            wr8(m, a5 - 0x5D64u, t);
            if (t != 4u) {                      /* 0x0037F4..0x0037FA */
                wr8(m, a5 - 0x5D87u, rd8(m, a5 - 0x5D87u) | (1u << 4)); /* 0x0037FC */
                goto done;
            }
            wr8(m, a5 - 0x5D68u, 1u);           /* 0x003804 */
            wr8(m, a5 - 0x5D64u, 0u);           /* 0x00380A */
        }
        {
            uint8_t t = (uint8_t)(rd8(m, a5 - 0x5D64u) + 1u); /* 0x00380E */
            wr8(m, a5 - 0x5D64u, t);
            if (t != 4u) {                      /* 0x003812..0x003818 */
                wr8(m, a5 - 0x5D87u, rd8(m, a5 - 0x5D87u) & (uint8_t)~(1u << 4)); /* 0x00381A */
                goto done;
            }
            wr8(m, a5 - 0x5D68u, 0u);           /* 0x003822 */
            wr8(m, a5 - 0x5D64u, 0u);           /* 0x003826 */
            wr8(m, a5 - 0x5D6Cu, (uint8_t)(rd8(m, a5 - 0x5D6Cu) - 1u)); /* 0x00382A */
        }
    }

done:
    r->a[7] += 4u;                              /* 0x00382E rts */
    return 0;
}
