/* ROM 0x0E99E8: IRQ2 dispatch through the VBlank callback slot and return
 * from a format-0 exception. The stock callback 0x0E9A48 reads input ports. */
#include "bb_auto.h"

int Bb_0E99E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[7];
    uint32_t saved = frame - 56u;
    uint32_t callback;

    r->sr |= 0x0700u;                         /* 0x0E99E8 ori.w, 0x0E99EC nop */
    /* 0x0E99EE movem.l d0-d7/a0-a4/a6,-(a7) */
    for (unsigned i = 0; i < 8; ++i)
        wr32(m, saved + 4u * i, r->d[i]);
    for (unsigned i = 0; i < 5; ++i)
        wr32(m, saved + 32u + 4u * i, r->a[i]);
    wr32(m, saved + 52u, r->a[6]);
    r->a[7] = saved;

    callback = rd32(m, r->a[5] - 0x7FF0u);   /* 0x0E99F2 */
    r->d[0] = callback;
    r->sr = (uint16_t)((r->sr & ~0x0Fu) | ((callback >> 31) << 3) | (callback == 0u ? 4u : 0u));
    if (callback != 0u) {                    /* 0x0E99F6 */
        r->a[0] = callback;                   /* 0x0E99F8 */
        push_long(m, r, 0x0E99FCu);           /* 0x0E99FA jsr (a0) */
        if (callback != 0x0E9AECu || Bb_0E9AEC(m, r) < 0)
            return -1;
    }

    /* 0x0E99FC movem.l (a7)+,d0-d7/a0-a4/a6 */
    for (unsigned i = 0; i < 8; ++i)
        r->d[i] = rd32(m, saved + 4u * i);
    for (unsigned i = 0; i < 5; ++i)
        r->a[i] = rd32(m, saved + 32u + 4u * i);
    r->a[6] = rd32(m, saved + 52u);
    if (rd16(m, frame + 6u) & 0xF000u)       /* 0x0E9A00 rte, format 0 */
        return -1;
    r->sr = rd16(m, frame);
    r->pc = rd32(m, frame + 2u) & 0xFFFFFFu;
    r->a[7] = frame + 8u;
    return 0;
}
