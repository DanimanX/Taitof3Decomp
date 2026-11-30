/* ROM 0x00C936: play-time display: the frame counter A5+0x198 gives the
 * seconds digit ((t / 60) mod 10) as a tile from 0x00C96E in the record
 * A5-0x6A98 and the minutes (t / 600) in the next record (tile 0 when 0). */
#include "bb_auto.h"

int Bb_00C936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 - 0x6A98u, d0;
    uint16_t q;

    d0 = rd16(m, a5 + 0x198u);                 /* 0x00C93A-0x00C93C */
    d0 = ((d0 % 60u) << 16) | (d0 / 60u);      /* 0x00C940 divu.w #$3c */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x00C944 ext.l */
    d0 = ((d0 / 10u) << 16) | (d0 % 10u);      /* 0x00C946 divu.w #$a ; swap */
    wr16(m, a0 + 4u, rd16(m, 0x0000C96Eu + (uint32_t)(uint16_t)d0 * 2u)); /* 0x00C94C */
    a0 += 0x20u;                               /* 0x00C952 */
    d0 = rd16(m, a5 + 0x198u);                 /* 0x00C956-0x00C958 */
    q = (uint16_t)(d0 / 600u);
    d0 = ((d0 % 600u) << 16) | q;              /* 0x00C95C divu.w #$258 */
    wr16(m, a0 + 4u, q);                       /* 0x00C960 */
    if (q != 0u)                               /* 0x00C964 beq */
        wr16(m, a0 + 4u, rd16(m, 0x0000C96Eu + (uint32_t)q * 2u)); /* 0x00C966 */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x00C96C rts */
    return 0;
}
