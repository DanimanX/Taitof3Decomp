/* ROM 0x1435CC: tick 16 ten-byte timers at A4+0x60.  For each live slot
 * (word != 0) decrement its delay word at +2; when that hits <= 0 advance the
 * slot index word at +0, reload the delay from the word table at 0x143602
 * (index*2), and zero the index if the table entry is negative. */
#include "ea_auto.h"

int Ea_1435CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x60u;                      /* 0x1435CC lea $60(a4),a0 */
    uint32_t a1 = 0x00143602u;                     /* 0x1435D0 lea $143602(pc),a1 */
    uint16_t d0, v, w;
    int16_t  idx;

    r->d[0] = set_word(r->d[0], 0x000Fu);          /* 0x1435D4 move.w #$f,d0 */

    for (;;) {
        if (rd16(m, a0) != 0) {                    /* 0x1435D8 tst.w / beq.w */
            v = (uint16_t)(rd16(m, a0 + 0x02u) - 1u); /* 0x1435DE subq.w #1,$2(a0) */
            wr16(m, a0 + 0x02u, v);
            if ((int16_t)v <= 0) {                 /* 0x1435E2 bgt.w */
                wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u)); /* 0x1435E6 addq.w */
                r->d[1] = set_word(r->d[1], rd16(m, a0));   /* 0x1435E8 move.w */
                idx = (int16_t)rd16(m, a0);
                w = rd16(m, a1 + (uint32_t)((int32_t)idx * 2)); /* 0x1435EA */
                wr16(m, a0 + 0x02u, w);
                if ((int16_t)w < 0)            /* 0x1435F0 bpl.w */
                    wr16(m, a0, 0x0000u);      /* 0x1435F4 move.w #0,(a0) */
            }
        }
        a0 += 0x0Au;                               /* 0x1435F8 lea $a(a0),a0 */
        d0 = (uint16_t)(r->d[0] - 1u);             /* 0x1435FC dbra d0 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu)
            break;
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x143600 rts */
    return 0;
}
