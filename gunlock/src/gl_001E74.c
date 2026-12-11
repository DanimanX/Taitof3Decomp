/* ROM 0x001E74: shared hex-digit loop tail of 0x001E50/5A/64/6E; prints (SP).w+1 nibbles from D0 into tile RAM at A0 (stride 0x80), restores D2.w from SP+2, and returns. */
#include "gl_auto.h"

int Gl_001E74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];
    uint16_t cnt;

    for (;;) {
        d0 = (d0 << 4) | (d0 >> 28);                /* 0x001E74 rol.l #$4, d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(d0 & 0xFu)); /* 0x001E76..0x001E78 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x00001E90u + (r->d[2] & 0xFFFFu)); /* 0x001E7C */
        wr16(m, a0, (uint16_t)r->d[1]);             /* 0x001E80 move.w d1, (a0) */
        a0 += 0x80u;                                /* 0x001E82 lea.l $80(a0), a0 */
        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);    /* 0x001E86 subq.w #$1, (a7) */
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0)                       /* 0x001E88 bpl.b $1e74 */
            break;
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 2u;                                  /* 0x001E8A addq.w #$2, a7 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x001E8C move.w (a7)+, d2 */
    r->a[7] += 6u;                                  /* pop d2.w (2) + rts (4) */
    return 0;
}
