/* ROM 0x0AF058: D5 = colour nibble for the item A4: from the per-round
 * table *(0x0AF084 + 4*round A5+0xF6) (0x0AF104 when the stage word A5+0x1E2
 * equals A5+0xF8), entry (A4+0x27 & 3). A1 is left at the table. */
#include "bb_auto.h"

int Bb_0AF058(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = 0x000AF084u;
    uint16_t d5;

    d5 = rd16(m, a5 + 0x1E2u);                 /* 0x0AF05C */
    if (d5 == rd16(m, a5 + 0xF8u))             /* 0x0AF060 */
        a1 = 0x000AF104u;                      /* 0x0AF066 */
    d5 = rd16(m, a5 + 0xF6u);                  /* 0x0AF06A */
    a1 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d5 * 4u); /* 0x0AF06E */
    d5 = (uint16_t)(rd8(m, r->a[4] + 0x27u) & 3u); /* 0x0AF072-0x0AF076 */
    d5 = (uint16_t)(rd8(m, a1 + d5) & 0x0Fu);  /* 0x0AF07A-0x0AF07E */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x0AF082 rts */
    return 0;
}
