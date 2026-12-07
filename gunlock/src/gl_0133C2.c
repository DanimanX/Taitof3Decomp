/* ROM 0x0133C2: Clamp scroll X target D0 within +-0x6600 of current camera X (A5-0x2968) and stage bounds [A5-0x3D10, A5-0x3D0C] */
#include "gl_auto.h"

int Gl_0133C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int32_t d0 = (int32_t)r->d[0];
    int32_t d1;
    int32_t max_v, min_v;

    push_long(m, r, r->d[1]);                       /* 0x0133C2 move.l d1, -(a7) */
    d1 = (int32_t)rd32(m, a5 - 0x2968u) - 0x6600;   /* 0x0133C4..0x0133C8 */
    if (d0 <= d1) {                                 /* 0x0133CE..0x0133D0 cmp.l d1, d0 ; ble */
        d0 = d1;                                    /* 0x0133E0 move.l d1, d0 */
    } else {
        d1 = (int32_t)rd32(m, a5 - 0x2968u) + 0x6600; /* 0x0133D2..0x0133D6 */
        if (d0 >= d1) {                             /* 0x0133DC..0x0133DE cmp.l d1, d0 ; blt */
            d0 = d1;                                /* 0x0133E0 move.l d1, d0 */
        }
    }

    max_v = (int32_t)rd32(m, a5 - 0x3D0Cu);         /* 0x0133E2 */
    min_v = (int32_t)rd32(m, a5 - 0x3D10u);         /* 0x0133EE */
    if (d0 > max_v) {                               /* 0x0133E6 ble */
        d0 = max_v;                                 /* 0x0133E8 */
    } else if (d0 < min_v) {                        /* 0x0133F2 bge */
        d0 = min_v;                                 /* 0x0133F4 */
    }

    r->d[0] = (uint32_t)d0;
    r->d[1] = rd32(m, r->a[7]);                     /* 0x0133F8 move.l (a7)+, d1 */
    r->a[7] = sp + 4u;                              /* 0x0133FA rts */
    return 0;
}
