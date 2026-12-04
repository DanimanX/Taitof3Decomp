/* ROM 0x0E90A6: initialize sound shared RAM and select the sound data. */
#include "bb_auto.h"

/* ROM 0x0F41B8: clear sound DPRAM and reset the sound command state. */
static int init_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];

    /* 0x0F41B8: movem.l d0-d7/a0-a6,-(a7). The scratch registers
     * below are local, so the restore only needs to reset SP. */
    for (int i = 6; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 7; i >= 0; --i)
        push_long(m, r, r->d[i]);

    wr16(m, 0xC80000u, 0u);                   /* 0x0F41BC: release sound reset */
    for (uint32_t offset = 0; offset < F3_DPRAM_SIZE; offset += 4u)
        wr32(m, F3_DPRAM_BASE + offset, 0u);  /* 0x0F41C2-0x0F41D0 */

    if (rd32(m, 0x324u) != 0u) {              /* 0x0F41D4-0x0F41D8 */
        /* 0x0F41DA (no capture reaches it yet, not counted): alternate
         * sound data in RAM, copied from ROM if the TAITO header is absent. */
        if (rd32(m, 0x418000u) != 0x54414954u || rd8(m, 0x418004u) != 0x4Fu)
            return -1;                       /* 0x0F4216: 0x0F4AFC */
        wr32(m, a5 - 0x7348u, 0x418008u);     /* 0x0F420C-0x0F4214 */
    } else {
        wr32(m, a5 - 0x7348u, 0x0E8000u);     /* 0x0F4226 */
    }
    wr8(m, a5 - 0x7344u, 0u);                 /* 0x0F422E */
    r->a[7] = sp + 4u;                       /* 0x0F4232-0x0F4236 */
    return 0;
}

int Bb_0E90A6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0E90ACu);               /* 0x0E90A6: jsr */
    if (init_sound(m, r) < 0)
        return -1;
    r->a[7] += 4u;                           /* 0x0E90AC: rts */
    return 0;
}
