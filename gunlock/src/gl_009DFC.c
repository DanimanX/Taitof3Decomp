/* ROM 0x009DFC: initialize 0x70 longs of three A5 tables (-0x5C8C, -0x5904, -0x5AC8) to 0, 0x00800080, 0x003F003F. */
#include "gl_auto.h"

int Gl_009DFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x5C8Cu;                 /* 0x009E0A lea.l -$5c8c(a5), a0 */
    uint32_t a1 = a5 - 0x5904u;                 /* 0x009E0E lea.l -$5904(a5), a1 */
    uint32_t a2 = a5 - 0x5AC8u;                 /* 0x009E12 lea.l -$5ac8(a5), a2 */
    uint16_t i;

    for (i = 0u; i <= 0x6Fu; i++) {             /* 0x009E16..0x009E20 move.w #$6f, d3; dbra d3 */
        wr32(m, a0, 0u);                        /* 0x009E1A move.l d0, (a0)+ */
        a0 += 4u;
        wr32(m, a1, 0x00800080u);               /* 0x009E1C move.l d1, (a1)+ */
        a1 += 4u;
        wr32(m, a2, 0x003F003Fu);               /* 0x009E1E move.l d2, (a2)+ */
        a2 += 4u;
    }

    r->d[0] = 0u;                               /* 0x009DFC moveq #0, d0 */
    r->d[1] = 0x00800080u;                      /* 0x009DFE move.l #$800080, d1 */
    r->d[2] = 0x003F003Fu;                      /* 0x009E04 move.l #$3f003f, d2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x009E24 rts */
    return 0;
}
