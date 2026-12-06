/* ROM 0x0CCE32: update boss diagonal position (+6/+0xA) by step 0x0CCEAC
 * along direction +0x62(A6) (0..3) and set facing bit 0 of +3(A6) from 0x0CCE7C.
 * Fixed (stack compare): the dispatched jsr ([$cce6c,pc,d0.w*4]) resumes at 0x0CCE46, not 0x0CCE48; push the right return PC.
 */
#include "bb_auto.h"

/* ROM 0x0CCEAC: compute boss diagonal step D5 from +0x60(A6) and flags. */
static void h_0CCEAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)(rd16(m, a6 + 0x60u) >> 1);
    uint32_t d0 = rd32(m, 0x000CCEFEu + (uint32_t)(int16_t)d0w * 4u);
    uint32_t d5 = r->d[5] + d0;

    r->d[0] = d0;
    if (rd8(m, a6 + 0x76u) & 0x20u)
        d5 += 0x00008000u;
    if (!(rd8(m, a6 + 0x76u) & 0x01u)) {
        if ((rd8(m, a6 + 1u) & 0x02u) || (rd8(m, a6 + 1u) & 0x01u)) {
            uint8_t cnt = (uint8_t)(rd8(m, a6 + 0x77u) + 1u);

            wr8(m, a6 + 0x77u, cnt);
            if ((int8_t)cnt >= 2)
                wr8(m, a6 + 0x76u, (uint8_t)(rd8(m, a6 + 0x76u) | 0x01u));
            else
                d5 += 0x00008000u;
        } else {
            d5 += 0x00008000u;
        }
    }
    r->d[5] = d5;
    r->a[7] += 4u;
}

int Bb_0CCE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t saved_d5 = r->d[5];
    uint8_t dir;

    r->a[7] -= 4u;                             /* 0x0CCE32 movem.l d5,-(a7) */
    wr32(m, r->a[7], saved_d5);
    push_long(m, r, 0x000CCE3Au);              /* 0x0CCE36 bsr.w 0x0CCEAC */
    h_0CCEAC(m, r);

    dir = rd8(m, a6 + 0x62u);                  /* 0x0CCE3A-0x0CCE3C */
    r->d[0] = (uint32_t)dir;
    push_long(m, r, 0x000CCE46u);              /* 0x0CCE40 jsr ([$cce6c,pc,d0.w*4]) */
    switch (dir) {
    case 0:                                    /* 0x0CCE84 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - r->d[5]);
        r->a[7] += 4u;
        break;
    case 1:                                    /* 0x0CCE8E */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - r->d[5]);
        r->a[7] += 4u;
        break;
    case 2:                                    /* 0x0CCE98 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[5]);
        r->a[7] += 4u;
        break;
    case 3:                                    /* 0x0CCEA2 */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]);
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[5]);
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    dir = rd8(m, a6 + 0x62u);                  /* 0x0CCE48-0x0CCE4A */
    r->d[0] = (uint32_t)dir;
    if (rd16(m, 0x000CCE7Cu + (uint32_t)dir * 2u) == 0u) /* 0x0CCE4E-0x0CCE56 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x01u)); /* 0x0CCE58 */
    else
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x01u));  /* 0x0CCE60 */

    r->d[5] = rd32(m, r->a[7]);                /* 0x0CCE66 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0CCE6A rts */
    return 0;
}
