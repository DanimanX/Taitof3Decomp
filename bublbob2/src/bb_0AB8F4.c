/* ROM 0x0AB8F4: compute round bonus / item table index into A5+0x6CA8 from the
 * remaining time A5+0x1A6 (normal path) or Line-A 0xA014 (6EC2/6A63 branches,
 * untranslated), and clear A5+0x6EC2 / A5+0x6A63 / bit 0 of A5+0x6A61. */
#include "bb_auto.h"

int Bb_0AB8F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a1;

    wr32(m, a5 + 0x6CA8u, 0u);                /* 0x0AB8F4 clr.l $6ca8(a5) */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) & ~0x01u)); /* 0x0AB8F8 */
    if (rd8(m, a5 + 0x6EC2u) != 0u) {          /* 0x0AB8FE */
        /* 0x0AB930-0x0AB93A (no capture reaches it yet, not counted; uses Line-A 0xA014) */
        return -1;
    }
    if (rd8(m, a5 + 0x6A63u) != 0u) {          /* 0x0AB904 */
        /* 0x0AB936-0x0AB93A (no capture reaches it yet, not counted; uses Line-A 0xA014) */
        return -1;
    }
    a1 = 0x000AB958u;                          /* 0x0AB90A lea $ab958(pc),a1 */
    d1 = rd16(m, a5 + 0x01A6u);                /* 0x0AB90E-0x0AB910 */
    if ((uint16_t)d1 > 0x0708u)                /* 0x0AB914 cmpi.w #$708,d1 ; bls */
        d1 = 0x0708u;                          /* 0x0AB91A move.w #$708,d1 */
    d0 = 0x0708u - d1;                         /* 0x0AB91E-0x0AB924 */
    d1 = d0 % 0x3Cu;                           /* 0x0AB926 divul.l #$3c,d1:d0 */
    d0 = d0 / 0x3Cu;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    wr16(m, a5 + 0x6CA8u, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u)); /* 0x0AB948 */
    wr8(m, a5 + 0x6EC2u, 0u);                  /* 0x0AB94E */
    wr8(m, a5 + 0x6A63u, 0u);                  /* 0x0AB952 */
    r->a[7] += 4u;                             /* 0x0AB956 rts */
    return 0;
}
