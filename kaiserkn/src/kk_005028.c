/* ROM 0x005028: enable/configure (Z=0) or disable (Z=1) object A0 palette/state slot via Kk_000C3E and set/clear bit 7 of A0+2. */
#include "kk_auto.h"

int Kk_005028(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w;

    if ((r->sr & 0x0004u) != 0u) {                                 /* 0x005028 beq.b $5046 */
        push_long(m, r, a0);                                       /* 0x005046 move.l a0,-(a7) */
        push_word(m, r, 0x0004u);                                  /* 0x005048 move.w #$4,-(a7) */
        push_long(m, r, 0x00005050u);                              /* 0x00504C jsr $c3e.w */
        if (Kk_000C3E(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x005050 addq.l #$6,a7 */
        wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) & ~0x80u));      /* 0x005052 bclr.b #$7,$2(a0) */
        r->d[0] = 4u;                                              /* 0x005058 moveq #$4,d0 */
        r->a[7] += 4u;                                             /* 0x00505A rts */
        return 0;
    }

    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x00502A andi.w #$ff,d0 */
    d0w = rd16(m, 0x00004108u + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x00502E move.w $f0d8(pc,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, a0);                                           /* 0x005034 move.l a0,-(a7) */
    push_word(m, r, d0w);                                          /* 0x005036 move.w d0,-(a7) */
    push_long(m, r, 0x0000503Cu);                                  /* 0x005038 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00503C addq.l #$6,a7 */
    wr8(m, a0 + 2u, (uint8_t)(rd8(m, a0 + 2u) | 0x80u));           /* 0x00503E bset.b #$7,$2(a0) */
    r->a[7] += 4u;                                                 /* 0x005044 rts */
    return 0;
}
