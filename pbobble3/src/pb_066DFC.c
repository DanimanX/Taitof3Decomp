/* ROM 0x066DFC: clear layer-2 tilemap RAM (0x612000..0x613FFF), line RAM (0x62A200..0x62A3FF), and A5 scroll/state words. */
#include "pb_auto.h"

int Pb_066DFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 16u;                                 /* 0x066DFC movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    a0 = 0x00612000u;                                   /* 0x066E00 lea.l $612000.l,a0 */
    d0 = 0x07FFu;                                       /* 0x066E06 move.w #$7ff,d0 */
    do {                                                /* 0x066E0A..0x066E0E */
        wr32(m, a0, 0u);                                /* 0x066E0C move.l d1,(a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);

    a0 = 0x0062A200u;                                   /* 0x066E12 lea.l $62a200.l,a0 */
    d0 = 0x00FFu;                                       /* 0x066E18 move.w #$ff,d0 */
    do {                                                /* 0x066E1C..0x066E1E */
        wr16(m, a0, 0u);                                /* 0x066E1C move.w d1,(a0)+ */
        a0 += 2u;
    } while (d0-- != 0u);

    wr16(m, a5 - 0x7F0Au, 0u);                          /* 0x066E22 move.w d1,-$7f0a(a5) */
    wr16(m, a5 - 0x7F06u, 0u);                          /* 0x066E26 move.w d1,-$7f06(a5) */
    wr16(m, a5 - 0x7EE2u, 0u);                          /* 0x066E2A move.w d1,-$7ee2(a5) */
    wr16(m, a5 - 0x7EDEu, 0u);                          /* 0x066E2E move.w d1,-$7ede(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x066E32 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                  /* 0x066E36 rts */
    return 0;
}
