/* ROM 0x04D56C: spawn particle type 5 at (A5+0x5E90, 0x022E0F4F) with vel (0x10000, 0) via 0x04D1CE. */
#include "kk_auto.h"

int Kk_04D56C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2;

    r->d[0] = 0x00010000u;                                         /* 0x04D56C move.l #$10000,d0 */
    r->d[1] = 0u;                                                  /* 0x04D572 moveq #$0,d1 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[5] + 0x5E90u);     /* 0x04D574 move.w $5e90(a5),d2 */
    d2 = (d2 << 16) | (d2 >> 16);                                  /* 0x04D578 swap d2 */
    r->d[2] = d2;
    r->d[3] = 0x022E0F4Fu;                                         /* 0x04D57A move.l #$22e0f4f,d3 */
    r->d[4] = 5u;                                                  /* 0x04D580 moveq #$5,d4 */
    return Kk_04D1CE(m, r);                                       /* 0x04D582 jmp $4d1ce(pc) */
}
