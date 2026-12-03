/* ROM 0x0D5134: classify the target's relative height and tick the movement timer. */
#include "bb_auto.h"

int Bb_0D5134(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    r->a[0] = rd32(m, enemy + 0x7Cu);                    /* 0x0D5134 */
    uint16_t height = (uint16_t)(rd16(m, r->a[0] + 0x0Au) - rd16(m, enemy + 0x0Au)); /* 0x0D5138–0x0D513C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | height;
    if (height == 0u) {                                  /* 0x0D5140 */
        wr8(m, enemy + 0x6Au, 0u);                       /* 0x0D5142 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D5146 */
        wr8(m, enemy + 0x6Du, 2u);                       /* 0x0D514A / 0x0D5150 */
    } else if (height & 0x8000u) {                       /* 0x0D5152–0x0D5154 */
        wr8(m, enemy + 0x6Du, 0u);                       /* 0x0D5156 / 0x0D515A */
    } else {
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D515C */
        wr8(m, enemy + 0x6Du, 1u);                       /* 0x0D5160 */
    }

    uint16_t timer = (uint16_t)(rd16(m, enemy + 0x60u) - 1u);
    wr16(m, enemy + 0x60u, timer);                       /* 0x0D5166 */
    if (timer & 0x8000u) {                                /* 0x0D516A */
        timer = rd16(m, enemy + 0x7Au);                   /* 0x0D516C */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | timer;
        wr16(m, enemy + 0x60u, timer);                   /* 0x0D5170 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D5174 */
        wr8(m, enemy + 0x67u, rd8(m, enemy + 0x67u) ^ 1u); /* 0x0D5178 */
    }
    r->a[7] += 4u;                                       /* 0x0D517E */
    return 0;
}
