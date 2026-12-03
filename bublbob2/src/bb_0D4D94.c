/* ROM 0x0D4D94: replace the current, saved and target angles using the saved angle's quadrant. */
#include "bb_auto.h"

/* ROM 0x0D4E0A: return immediately. */
static void return_from_hook(f3regs_t *r)
{
    r->a[7] += 4u;                                      /* 0x0D4E0A */
}

int Bb_0D4D94(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6];

    push_long(m, r, 0x0D4D98u);                         /* 0x0D4D94 */
    return_from_hook(r);
    const uint8_t quadrant = rd8(m, object + 0x63u) >> 6; /* 0x0D4D98-0x0D4D9E */
    const uint8_t angle = rd8(m, 0x0D4DB2u + quadrant); /* 0x0D4DA0 */
    r->d[2] = angle;
    wr8(m, object + 0x60u, angle);                       /* 0x0D4DA4 */
    wr8(m, object + 0x63u, angle);                       /* 0x0D4DA8 */
    wr8(m, object + 0x62u, angle);                       /* 0x0D4DAC */
    r->a[7] += 4u;                                      /* 0x0D4DB0 */
    return 0;
}
