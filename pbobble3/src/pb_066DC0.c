/* ROM 0x066DC0: clear layer-1 tilemap RAM (0x610000..0x611FFF), line RAM (0x62A000..0x62A1FF), and A5 scroll/state words. */
#include "pb_auto.h"

int Pb_066DC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 16u;                                 /* 0x066DC0 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    a0 = 0x00610000u;                                   /* 0x066DC4 lea.l $610000.l,a0 */
    d0 = 0x07FFu;                                       /* 0x066DCA move.w #$7ff,d0 */
    do {                                                /* 0x066DCE..0x066DD2 */
        wr32(m, a0, 0u);                                /* 0x066DD0 move.l d1,(a0)+ */
        a0 += 4u;
    } while (d0-- != 0u);

    a0 = 0x0062A000u;                                   /* 0x066DD6 lea.l $62a000.l,a0 */
    d0 = 0x00FFu;                                       /* 0x066DDC move.w #$ff,d0 */
    do {                                                /* 0x066DE0..0x066DE2 */
        wr16(m, a0, 0u);                                /* 0x066DE0 move.w d1,(a0)+ */
        a0 += 2u;
    } while (d0-- != 0u);

    wr16(m, a5 - 0x7F12u, 0u);                          /* 0x066DE6 move.w d1,-$7f12(a5) */
    wr16(m, a5 - 0x7F0Eu, 0u);                          /* 0x066DEA move.w d1,-$7f0e(a5) */
    wr16(m, a5 - 0x7EEAu, 0u);                          /* 0x066DEE move.w d1,-$7eea(a5) */
    wr16(m, a5 - 0x7EE6u, 0u);                          /* 0x066DF2 move.w d1,-$7ee6(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x066DF6 movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                  /* 0x066DFA rts */
    return 0;
}
