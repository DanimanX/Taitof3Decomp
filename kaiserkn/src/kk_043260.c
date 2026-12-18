/* ROM 0x043260: compute character portrait scroll/zoom offsets via Kk_029E20 and store to A5-0x7ED4/0x7EDC (P1, A6-0x20==0) or A5-0x7EB4/0x7EBC (P2). */
#include "kk_auto.h"

int Kk_043260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d6w = rd16(m, a6 - 8u);                               /* 0x043260 move.w -$8(a6),d6 */

    r->d[6] = set_word(r->d[6], d6w);
    if (rd16(m, a6 - 0x20u) == 0u) {                               /* 0x043264..0x043268 tst.w -$20(a6) ; bne.b $4329a */
        r->d[2] = 0x00010000u | d6w;                               /* 0x04326A..0x04326E moveq #$1,d2 ; swap d2 ; move.w d6,d2 */
        r->d[0] = set_word(r->d[0], 0x00CCu);                      /* 0x043270 move.w #$cc,d0 */
        r->d[1] = set_word(r->d[1], 0x0091u);                      /* 0x043274 move.w #$91,d1 */
        push_long(m, r, 0x0004327Eu);                              /* 0x043278 jsr $29e20.l */
        if (Kk_029E20(m, r) < 0) {
            return -1;
        }
        wr32(m, a5 - 0x7ED4u, r->d[0]);                            /* 0x04327E move.l d0,-$7ed4(a5) */
        r->d[1] = r->d[1] + 0x00080000u - rd32(m, a6 - 0x0Cu);     /* 0x043282..0x043288 addi.l #$80000,d1 ; sub.l -$c(a6),d1 */
        wr32(m, a5 - 0x7EDCu, r->d[1]);                            /* 0x04328C move.l d1,-$7edc(a5) */
        wr8(m, a5 + 0x40CAu, (uint8_t)r->d[2]);                    /* 0x043290 move.b d2,$40ca(a5) */
        wr8(m, a5 + 0x40CFu, (uint8_t)r->d[3]);                    /* 0x043294 move.b d3,$40cf(a5) */
        r->a[7] += 4u;                                             /* 0x043298 rts */
        return 0;
    }

    r->d[2] = 0x00030000u | d6w;                                   /* 0x04329A..0x04329E moveq #$3,d2 ; swap d2 ; move.w d6,d2 */
    r->d[0] = set_word(r->d[0], 0x0074u);                          /* 0x0432A0 move.w #$74,d0 */
    r->d[1] = set_word(r->d[1], 0x0091u);                          /* 0x0432A4 move.w #$91,d1 */
    push_long(m, r, 0x000432AEu);                                  /* 0x0432A8 jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 - 0x7EB4u, r->d[0]);                                /* 0x0432AE move.l d0,-$7eb4(a5) */
    r->d[1] = r->d[1] + 0x00080000u - rd32(m, a6 - 0x0Cu);         /* 0x0432B2..0x0432B8 addi.l #$80000,d1 ; sub.l -$c(a6),d1 */
    wr32(m, a5 - 0x7EBCu, r->d[1]);                                /* 0x0432BC move.l d1,-$7ebc(a5) */
    wr8(m, a5 + 0x40CEu, (uint8_t)r->d[2]);                        /* 0x0432C0 move.b d2,$40ce(a5) */
    wr8(m, a5 + 0x40CBu, (uint8_t)r->d[3]);                        /* 0x0432C4 move.b d3,$40cb(a5) */
    r->a[7] += 4u;                                                 /* 0x0432C8 rts */
    return 0;
}
