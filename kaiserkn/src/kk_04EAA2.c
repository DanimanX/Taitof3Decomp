/* ROM 0x04EAA2: walk walker A2 left until X <= target A2+0x10 (then transition to turn-around 0x04EB26 or 0x04EB98) and draw via 0x04EC56. */
#include "kk_auto.h"

int Kk_04EAA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EAA2..0x04EAA8 btst.b #0,$13a9(a5) ; bne.w $4ec56 */
        /* 0x04EC56 (not run in this copy, not counted here: validated in another file) */
        return Kk_04EC56(m, r);
    }

    d0w = rd16(m, a2 + 2u);                                        /* 0x04EAAC move.w $2(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w & 0x01E0u);                    /* 0x04EAB0 andi.w #$1e0,d0 */
    if ((d0w & 0x01E0u) == 0u) {                                   /* 0x04EAB4 bne.b $4eac8 */
        if (rd8(m, a2 + 0x0Bu) != 0u) {                            /* 0x04EAB6..0x04EABA tst.b $b(a2) ; bne.w $4eb8a */
            /* 0x04EB8A (not run in this copy, not counted here: validated in another file) */
            wr8(m, a2 + 0x0Au, (uint8_t)~rd8(m, a2 + 0x0Au));      /* 0x04EB8A not.b $a(a2) */
            wr16(m, a2, 0u);                                       /* 0x04EB8E clr.w (a2) */
            wr32(m, a2 - 0x0Cu, 0x0004EB98u);                      /* 0x04EB90 move.l #$4eb98,-$c(a2) */
            return Kk_04EB98(m, r);
        }
        d0w = rd16(m, a2 + 4u);                                    /* 0x04EABE move.w $4(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w <= (int16_t)rd16(m, a2 + 0x10u)) {        /* 0x04EAC2..0x04EAC6 cmp.w $10(a2),d0 ; ble.b $4eb1a */
            /* 0x04EB1A (not run in this copy, not counted here: validated in another file) */
            wr16(m, a2, 0x0013u);                                  /* 0x04EB1A move.w #$13,(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004EB26u);                      /* 0x04EB1E move.l #$4eb26,-$c(a2) */
            return Kk_04EB26(m, r);
        }
    }

    push_long(m, r, 0x0004EACCu);                                  /* 0x04EAC8 jsr $4ec00(pc) */
    Kk_04EC00(m, r);
    wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0x0020u));      /* 0x04EACC addi.w #$20,$2(a2) */
    return Kk_04EC56(m, r);                                    /* 0x04EAD2 bra.w $4ec56 */
}
