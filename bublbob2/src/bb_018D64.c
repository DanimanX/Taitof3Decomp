/* ROM 0x018D64: player control routine (object A6, input record
 * *(A6+0x7C)): the shot flag A5+0x26A+p is cleared; fire (bit 4 of +2, or
 * held bit 4 of +3 with autofire A5+0x21E8+p) shoots through 0x018158 unless
 * bit 6 of (A6) blocks it; right/left (bits 3/2 of +0) set the facing +0x53
 * (1 / -1) and flip bit 0 of +3; while not rising (+0x40 >= 0) up/down
 * (bits 1/0) move y by 0x7333 (16.16). */
#include "bb_auto.h"

int Bb_018D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0;
    uint16_t p = rd16(m, a6 + 0x7Au);
    uint8_t in;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | p;     /* 0x018D64 */
    wr8(m, a5 + 0x26Au + (uint32_t)(int32_t)(int16_t)p, 0u); /* 0x018D68 */
    a0 = rd32(m, a6 + 0x7Cu);                  /* 0x018D70 */
    r->a[0] = a0;
    if ((rd8(m, a0 + 2u) & 0x10u) ||           /* 0x018D74 */
        ((rd8(m, a0 + 3u) & 0x10u) && rd8(m, a5 + 0x21E8u + (uint32_t)(int32_t)(int16_t)p) != 0u)) { /* 0x018D7C-0x018D88 */
        wr8(m, a5 + 0x26Au + (uint32_t)(int32_t)(int16_t)p, 0u); /* 0x018D90-0x018D94 */
        if (!(rd8(m, a6) & 0x40u))             /* 0x018D9C */
            return -1;                         /* 0x018DA2 bsr.w 0x018158: shot, not translated yet */
    }
    in = rd8(m, a0);
    if (in & 0x08u) {                          /* 0x018DA6 */
        wr8(m, a6 + 0x53u, 1u);                /* 0x018DAC */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x018DB2 */
    } else if (in & 0x04u) {                   /* 0x018DBA */
        wr8(m, a6 + 0x53u, 0xFFu);             /* 0x018DC0 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x018DC6 */
    }
    if (!(rd32(m, a6 + 0x40u) & 0x80000000u)) { /* 0x018DCC tst.l ; bmi */
        if (in & 0x02u) {                      /* 0x018DD2 */
            r->d[0] = 0x7333u;
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x7333u); /* 0x018DD8-0x018DDE */
        } else if (in & 0x01u) {               /* 0x018DE4 */
            r->d[0] = 0x7333u;
            wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - 0x7333u); /* 0x018DEA-0x018DF0 */
        }
    }
    r->a[7] += 4u;                             /* 0x018DF4 rts */
    return 0;
}
