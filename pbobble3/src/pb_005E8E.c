/* ROM 0x005E8E: initialize character RAM blocks 0x61E0C0 (48 longs from ROM 0x005ED6) and 0x61E180 (15 solid color tiles). */
#include "pb_auto.h"

int Pb_005E8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00005ED6u;                      /* 0x005E8E lea.l $5ed6.l, a0 */
    uint32_t a1 = 0x0061E0C0u;                      /* 0x005E94 lea.l $61e0c0.l, a1 */
    uint16_t d0 = 0x002Fu;                          /* 0x005E9A move.w #$2f, d0 */
    uint32_t d1;

    do {
        wr32(m, a1, rd32(m, a0));                   /* 0x005E9E move.l (a0)+, (a1)+ */
        a0 += 4u;
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x005EA0 dbra d0, $5e9e */
    } while (d0 != 0xFFFFu);

    a0 = 0x00005ED6u;                               /* 0x005EA4 lea.l $5ed6.l, a0 */
    a1 = 0x0061E180u;                               /* 0x005EAA lea.l $61e180.l, a1 */
    d0 = 0x000Eu;                                   /* 0x005EB0 move.w #$e, d0 */
    d1 = 0x11111111u;                               /* 0x005EB4 move.l #$11111111, d1 */
    do {
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EBA move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EBC move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EBE move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EC0 move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EC2 move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EC4 move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EC6 move.l d1, (a1)+ */
        wr32(m, a1, d1); a1 += 4u;                  /* 0x005EC8 move.l d1, (a1)+ */
        d1 += 0x11111111u;                          /* 0x005ECA addi.l #$11111111, d1 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x005ED0 dbra d0, $5eba */
    } while (d0 != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x005ED4 rts */
    return 0;
}
