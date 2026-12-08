/* ROM 0x056A3E: scroll/offset clamp for the layer at A4+0x120: keep it within
 * [value-4, value] of A4+0x148, stepping it by 1 (down) or 4 (up). */
#include "gl_auto.h"

int Gl_056A3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t cur, tgt, res;
    int neg, gt4;

    /* 0x056A3E  move.w $148(a4),d0 : word op leaves the HIGH word of D0 alone */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0148u);
    r->d[0] = d0;

    /* 0x056A42  move.w d0,d1 : word op leaves the HIGH word of D1 alone */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d0 & 0x0000FFFFu);

    /* 0x056A44  sub.w $120(a4),d0  (word op: high word of d0 untouched) */
    cur = rd16(m, a4 + 0x0120u);
    tgt = (uint16_t)d0;
    res = (uint16_t)(tgt - cur);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)res;
    r->d[0] = d0;
    neg = (int16_t)res < 0;

    if (!neg) {
        /* 0x056A48  bpl.b $56a50  (taken) */
        /* 0x056A50  subq.w #4,d0  (word op: high word untouched) */
        res = (uint16_t)(res - 4u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)res;
        gt4 = ((int16_t)res > 0);
        if (gt4) {
            /* 0x056A5A  addq.w #4,$120(a4) */
            wr16(m, a4 + 0x0120u, (uint16_t)(cur + 4u));
        } else {
            /* 0x056A54  move.w d1,$120(a4) : low word of D1 */
            wr16(m, a4 + 0x0120u, (uint16_t)r->d[1]);
        }
    } else {
        /* 0x056A4A  subq.w #1,$120(a4) */
        wr16(m, a4 + 0x0120u, (uint16_t)(cur - 1u));
    }

    /* 0x056A5E  rts */
    r->a[7] = sp + 4u;
    return 0;
}
