/* ROM 0x0AF03A: next colour step of the flashing item A4: delay +0x26 = 9,
 * phase +0x27 cycles 0-3, tile from 0x0AF184 by the colour nibble
 * (0x0AF058). */
#include "bb_auto.h"

int Bb_0AF03A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x26u, 9u);                    /* 0x0AF03A */
    wr8(m, a4 + 0x27u, (uint8_t)((rd8(m, a4 + 0x27u) + 1u) & 3u)); /* 0x0AF040-0x0AF044 */
    push_long(m, r, 0x000AF04Eu);              /* 0x0AF04A bsr.w 0x0AF058 */
    Bb_0AF058(m, r);
    wr16(m, a4 + 4u, rd16(m, 0x000AF184u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u)); /* 0x0AF04E */
    r->a[7] += 4u;                             /* 0x0AF056 rts */
    return 0;
}
