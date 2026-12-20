/* ROM 0x00404C: Deferred draw-queue task; clears queue at 0xF84(A5), yields via 0x000A86, then dispatches queued (A0, A1) entries to 0x004098. */
#include "kk_auto.h"

int Kk_00404C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x0000404Cu:
        goto L_00404C;
    case 0x00004060u:
        goto L_004060;
    default:
        return -1;
    }

L_00404C:
    /* 0x00404C  lea.l $f8a(a5), a6 */
    r->a[6] = r->a[5] + 0x0F8Au;
L_004050:
    /* 0x004050  move.l a6, $f86(a5) */
    wr32(m, r->a[5] + 0x0F86u, r->a[6]);
    /* 0x004054  clr.w $f84(a5) */
    wr16(m, r->a[5] + 0x0F84u, 0u);
    /* 0x004058  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x00405C  jsr $a86.w */
    push_long(m, r, 0x00004060u);
    r->pc = 0x00000A86u;
    return 0;

L_004060:
    /* 0x004060  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x004062  move.w $f84(a5), d7 */
    d7w = rd16(m, r->a[5] + 0x0F84u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x004066  subq.w #$1, d7 */
    d7w = (uint16_t)(d7w - 1u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x004068  bmi.b $4050 */
    if ((d7w & 0x8000u) != 0u)
        goto L_004050;
    /* 0x00406A  movea.l a6, a4 */
    r->a[4] = r->a[6];
    for (;;) {
        /* 0x00406C  movea.l (a4)+, a0 */
        r->a[0] = rd32(m, r->a[4]);
        r->a[4] += 4u;
        /* 0x00406E  movea.l (a4)+, a1 */
        r->a[1] = rd32(m, r->a[4]);
        r->a[4] += 4u;
        /* 0x004070  jsr $4098(pc) */
        push_long(m, r, 0x00004074u);
        if (Kk_004098(m, r) != 0)
            return -1;
        /* 0x004074  dbra d7, $406c */
        d7w = (uint16_t)(r->d[7] - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if (d7w == 0xFFFFu)
            break;
    }
    /* 0x004078  bra.b $4050 */
    goto L_004050;
}
