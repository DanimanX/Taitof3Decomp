/* ROM 0x054248: check active/edge flags via 0x05425E for (A2, A3), then for (A0, A1). */
#include "kk_auto.h"

int Kk_054248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 8u;                                          /* 0x054248 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    r->a[0] = r->a[2];                                          /* 0x05424C movea.l a2,a0 */
    r->a[1] = r->a[3];                                          /* 0x05424E movea.l a3,a1 */
    push_long(m, r, 0x054254u);                                 /* 0x054250 jsr $5425e(pc) */
    Kk_05425E(m, r);

    r->a[0] = rd32(m, r->a[7] + 0u);                            /* 0x054254 movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp;

    push_long(m, r, 0x05425Cu);                                 /* 0x054258 jsr $5425e(pc) */
    Kk_05425E(m, r);

    r->a[7] += 4u;                                              /* 0x05425C rts */
    return 0;
}
