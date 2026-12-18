/* ROM 0x05539E: clear tilemap/character buffer 0x61C180..0x61DFF0 (or 0x613000..0x614000 when ROM 0x1FFFFE == 1). */
#include "kk_auto.h"

/* ROM 0x055382: zero words from 0x61C180 up to 0x61DFF0. */
static int helper_055382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061C180u;                                     /* 0x055382 movea.l #$61c180,a0 */
    uint32_t a1 = 0x0061E000u - 0x10u;                             /* 0x055388..0x05538E lea.l $61e000.l,a1 ; suba.l #$10,a1 */

    do {
        wr16(m, a0, 0u);                                           /* 0x055394 clr.w (a0)+ */
        a0 += 2u;
    } while (a0 != a1);                                            /* 0x055396..0x055398 cmpa.l a1,a0 ; bne.w $55394 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x05539C rts */
    return 0;
}

int Kk_05539E(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) == 1u) {                              /* 0x05539E..0x0553A6 cmpi.w #$1,$1ffffe.l ; beq.b $553ae */
        /* 0x0553AE -> 0x05C712 (no capture reaches it yet, not counted) */
        uint32_t sp = r->a[7];
        uint32_t a0 = 0x00613000u;
        uint32_t a1 = 0x00614000u;

        push_long(m, r, 0x000553B4u);
        r->a[7] -= 16u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->a[0]);
        wr32(m, r->a[7] + 12u, r->a[1]);
        do {
            wr32(m, a0, 0u);
            a0 += 4u;
        } while ((int32_t)a0 < (int32_t)a1);
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[0] = rd32(m, r->a[7] + 8u);
        r->a[1] = rd32(m, r->a[7] + 12u);
        r->a[7] = sp + 4u;
        return 0;
    }

    push_long(m, r, 0x000553ACu);                                  /* 0x0553A8 jsr $55382(pc) */
    helper_055382(m, r);
    r->a[7] += 4u;                                                 /* 0x0553AC rts */
    return 0;
}
