/* ROM 0x0439CC: zero 0x70 longs at 0x41A004, fill 0x70 longs at 0x41A1C8 with 0x003F003F and at 0x41A38C with 0x00800080. */
#include "kk_auto.h"

int Kk_0439CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = 0u;                                              /* 0x0439CC moveq #$0, d0 */
    uint32_t d1 = 0x00800080u;                                     /* 0x0439CE move.l #$800080, d1 */
    uint32_t d2 = 0x003F003Fu;                                     /* 0x0439D4 move.l #$3f003f, d2 */
    uint32_t a0 = 0x0041A004u;                                     /* 0x0439DA lea.l $41a004.l, a0 */
    uint32_t a1 = a0 + 0x0388u;                                    /* 0x0439E0 lea.l $388(a0), a1 */
    uint32_t a2 = a0 + 0x01C4u;                                    /* 0x0439E4 lea.l $1c4(a0), a2 */
    uint16_t d3w = 0x006Fu;                                        /* 0x0439E8 move.w #$6f, d3 */

    for (;;) {
        wr32(m, a0, d0);                                           /* 0x0439EC move.l d0, (a0)+ */
        a0 += 4u;
        wr32(m, a1, d1);                                           /* 0x0439EE move.l d1, (a1)+ */
        a1 += 4u;
        wr32(m, a2, d2);                                           /* 0x0439F0 move.l d2, (a2)+ */
        a2 += 4u;
        d3w = (uint16_t)(d3w - 1u);                                /* 0x0439F2 dbra d3, $439ec */
        if (d3w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                                 /* 0x0439F6 rts */
    return 0;
}
