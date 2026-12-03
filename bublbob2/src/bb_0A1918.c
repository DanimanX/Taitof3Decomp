/* ROM 0x0A1918: clear the active bits of the sprite and its task. */
#include "bb_auto.h"

int Bb_0A1918(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr8(m, sprite, (uint8_t)(rd8(m, sprite) & 0x7Fu)); /* 0x0A1918 bclr */
    wr8(m, task, (uint8_t)(rd8(m, task) & 0x7Fu));     /* 0x0A191C bclr */
    r->a[7] += 4u;                                    /* 0x0A1920 rts */
    return 0;
}
