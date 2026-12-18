/* ROM 0x040C2E: if A5+0x4560 is 0, compute two zoomed/flipped scroll pairs via Kk_029E20 for D6.w (banks 1 and 3) into A5-0x7ED4/7EDC/40CA/40CF and A5-0x7EB4/7EBC/40CE/40CB. */
#include "kk_auto.h"

int Kk_040C2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d6;

    if (rd8(m, a5 + 0x4560u) != 0u) {                              /* 0x040C2E..0x040C32 tst.b $4560(a5) ; bne.b $40c80 */
        r->a[7] += 4u;                                             /* 0x040C80 rts */
        return 0;
    }

    d6 = (r->d[6] << 16) | (r->d[6] >> 16);                        /* 0x040C34 swap d6 */
    r->d[6] = d6;

    r->d[2] = 0x00010000u | (uint16_t)d6;                          /* 0x040C36..0x040C3A moveq #$1, d2 ; swap d2 ; move.w d6, d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                          /* 0x040C3C move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                          /* 0x040C40 move.w #$70, d1 */
    push_long(m, r, 0x00040C4Au);                                  /* 0x040C44 jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 - 0x7ED4u, r->d[0]);                                /* 0x040C4A move.l d0, -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[1]);                                /* 0x040C4E move.l d1, -$7edc(a5) */
    wr8(m, a5 + 0x40CAu, (uint8_t)r->d[2]);                        /* 0x040C52 move.b d2, $40ca(a5) */
    wr8(m, a5 + 0x40CFu, (uint8_t)r->d[3]);                        /* 0x040C56 move.b d3, $40cf(a5) */

    r->d[2] = 0x00030000u | (uint16_t)d6;                          /* 0x040C5A..0x040C5E moveq #$3, d2 ; swap d2 ; move.w d6, d2 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                          /* 0x040C60 move.w #$a0, d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                          /* 0x040C64 move.w #$70, d1 */
    push_long(m, r, 0x00040C6Eu);                                  /* 0x040C68 jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 - 0x7EB4u, r->d[0]);                                /* 0x040C6E move.l d0, -$7eb4(a5) */
    wr32(m, a5 - 0x7EBCu, r->d[1]);                                /* 0x040C72 move.l d1, -$7ebc(a5) */
    wr8(m, a5 + 0x40CEu, (uint8_t)r->d[2]);                        /* 0x040C76 move.b d2, $40ce(a5) */
    wr8(m, a5 + 0x40CBu, (uint8_t)r->d[3]);                        /* 0x040C7A move.b d3, $40cb(a5) */

    r->d[6] = (d6 << 16) | (d6 >> 16);                             /* 0x040C7E swap d6 */
    r->a[7] += 4u;                                                 /* 0x040C80 rts */
    return 0;
}
