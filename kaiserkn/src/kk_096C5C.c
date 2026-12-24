/* ROM 0x096C5C: shared routine (was private in 62 files) */
#include "kk_auto.h"

/* 0x096C5C helper: write length-prefixed command buffer at A5+0x76A2 into sound DPRAM ring (A1+D1) */
int Kk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w;
    /* 0x096C5C lea.l $76a2(a5), a2 */
    r->a[2] = r->a[5] + 0x76A2u;
    /* 0x096C60 moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x096C62 move.b (a2)+, d0 */
    d0w = rd8(m, r->a[2]);
    r->a[2] += 1u;
    r->d[0] = d0w;
    /* 0x096C64 move.b d0, (a1, d1.w) */
    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, (uint8_t)d0w);
    /* 0x096C68 subq.w #$1, d0 */
    d0w = (uint16_t)(d0w - 1u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x096C6A bra.b $96c70 */
    for (;;) {
        /* 0x096C70 addq.w #$1, d1 */
        d1w = (uint16_t)(d1w + 1u);
        /* 0x096C72 andi.w #$3ff, d1 */
        d1w &= 0x03FFu;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        /* 0x096C76 dbra d0, $96c6c */
        d0w = (uint16_t)(d0w - 1u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0xFFFFu) break;
        /* 0x096C6C move.b (a2)+, (a1, d1.w) */
        wr8(m, r->a[1] + (uint32_t)(int16_t)d1w, rd8(m, r->a[2]));
        r->a[2] += 1u;
    }
    /* 0x096C7A rts */
    r->a[7] += 4u;
    return 0;
}
