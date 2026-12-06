/* ROM 0x0A5676: apply the next jitter pair to the credit sprite and scroll offsets.
 *
 * Fixed (stack check): the movem.l d0/a1,-(a7) save frame (D0 at SP-8, A1 at
 * SP-4) and its restore are now written. */
#include "bb_auto.h"

int Bb_0A5676(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_a1 = r->a[1];

    r->a[7] -= 8u;                            /* 0x0A5676 movem.l d0/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a1);

    if (rd8(m, a5 + 0x698Cu) & 2u) {          /* 0x0A567A / 0x0A5680 */
        uint32_t sprite = a5 - 0x6B78u;        /* 0x0A5688 */
        uint16_t index = rd16(m, a5 + 0x6988u); /* 0x0A568C */
        uint32_t table = 0x0A58C0u;            /* 0x0A5682 */

        uint16_t x = rd16(m, table + (uint32_t)(int32_t)(int16_t)index);
        uint16_t y = rd16(m, table + (uint32_t)(int32_t)(int16_t)(uint16_t)(index + 2u)); /* 0x0A56A2 */

        r->a[2] = sprite;
        wr16(m, a5 - 0x7D78u, x);             /* 0x0A5690 */
        wr16(m, sprite + 6u, (uint16_t)(x + 0x40u)); /* 0x0A5696 / 0x0A569C */
        wr16(m, a5 - 0x7D64u, y);             /* 0x0A56A4 */
        wr16(m, sprite + 0xAu, (uint16_t)(y + 0x90u)); /* 0x0A56AA / 0x0A56B0 */
        index = (uint16_t)(index + 4u);         /* 0x0A56B6 */
        wr16(m, a5 + 0x6988u, index == 0x40u ? 0u : index); /* 0x0A56BA–0x0A56C2 */
    }
    r->d[0] = sv_d0;                          /* 0x0A56C8 movem.l (a7)+,d0/a1 */
    r->a[1] = sv_a1;
    r->a[7] += 8u;
    r->a[7] += 4u;                            /* 0x0A56CA rts */
    return 0;
}
