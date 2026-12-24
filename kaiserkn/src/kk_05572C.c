/* ROM 0x05572C: compute direction angle from (A5+0x633A, A5+0x633E) to (A5+0x6342, A5+0x6344) via 0x0703D4 and store 4*sin and 4*cos velocity components via Kk_06FC8A/Kk_06FC8E at A5+0x6348/A5+0x634C. */
#include "kk_auto.h"

int Kk_05572C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6w;
    int32_t v;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x633Au));            /* 0x05572C move.w $633a(a5),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x633Eu));            /* 0x055730 move.w $633e(a5),d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x6342u));            /* 0x055734 move.w $6342(a5),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x6344u));            /* 0x055738 move.w $6344(a5),d3 */

    push_long(m, r, 0x00055742u);                                  /* 0x05573C jsr $703d4.l */
    if (Kk_0703D4(m, r) < 0) return -1;

    d6w = (uint16_t)r->d[0];                                       /* 0x055742 move.w d0,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[0] = set_word(r->d[0], (uint16_t)(d6w & 0x00FFu));        /* 0x055744 andi.w #$ff,d0 */

    push_long(m, r, 0x0005574Eu);                                  /* 0x055748 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    v = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;                   /* 0x05574E..0x055750 ext.l d0 ; lsl.l #$2,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a5 + 0x6348u, (uint32_t)v);                            /* 0x055752 move.l d0,$6348(a5) */

    r->d[0] = set_word(r->d[0], (uint16_t)(d6w & 0x00FFu));        /* 0x055756..0x055758 move.w d6,d0 ; andi.w #$ff,d0 */

    push_long(m, r, 0x00055762u);                                  /* 0x05575C jsr $6fc8e.l */
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    v = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;                   /* 0x055762..0x055764 ext.l d0 ; lsl.l #$2,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a5 + 0x634Cu, (uint32_t)v);                            /* 0x055766 move.l d0,$634c(a5) */

    r->a[7] += 4u;                                                 /* 0x05576A rts */
    return 0;
}
