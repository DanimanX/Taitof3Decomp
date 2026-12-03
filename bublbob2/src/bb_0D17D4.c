/* ROM 0x0D17D4: step boss HP bar fill animation on timer A5+0x6F0F, drawing
 * full/half bar tiles via Bb_01B434_copy until scaled count >= A5+0x6F0C. */
#include "bb_auto.h"

static void draw_tile(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a1, uint32_t ret)
{
    uint32_t a0 = rd32(m, a5 + 0x6F10u);

    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, a1);
    push_word(m, r, 0x0056u);
    push_long(m, r, a0);
    push_long(m, r, ret);
    Bb_01B434_copy(m, r);
    r->a[7] += 0x0Au;
    wr8(m, a5 + 0x6F14u, (uint8_t)(rd8(m, a5 + 0x6F14u) ^ 1u));
    wr8(m, a5 + 0x6F16u, (uint8_t)(rd8(m, a5 + 0x6F16u) + 1u));
}

int Bb_0D17D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t t = (uint8_t)(rd8(m, a5 + 0x6F0Fu) - 1u);

    wr8(m, a5 + 0x6F0Fu, t);                   /* 0x0D17D4 subq.b #1,$6f0f(a5) */
    if (t & 0x80u) {                           /* 0x0D17D8 bpl.w $d1864 */
        uint16_t d0, sh;

        wr8(m, a5 + 0x6F0Fu, 8u);              /* 0x0D17DC move.b #8,$6f0f(a5) */
        d0 = rd8(m, a5 + 0x6F16u);             /* 0x0D17E2-0x0D17E4 moveq #0,d0 ; move.b $6f16(a5),d0 */
        sh = (uint16_t)r->d[4];                /* 0x0D17E8 tst.w d4 */
        if (sh != 0u) {                        /* 0x0D17EA beq */
            sh &= 63u;                         /* 0x0D17EC lsl.w d4,d0 */
            d0 = (sh >= 16u) ? 0u : (uint16_t)(d0 << sh);
        }
        r->d[0] = d0;
        if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x6F0Cu)) { /* 0x0D17EE-0x0D17F2 cmp.w $6f0c(a5),d0 ; blt */
            if (rd8(m, a5 + 0x6F14u) == 0u)    /* 0x0D17F4-0x0D17F8 */
                wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) - 4u); /* 0x0D17FA */
            wr8(m, a5 + 0x6F0Eu, (uint8_t)(rd8(m, a5 + 0x6F0Eu) + 1u)); /* 0x0D1802 */
        } else if (rd8(m, a5 + 0x6F14u) == 0u) { /* 0x0D1808-0x0D180C */
            draw_tile(m, r, a5, 0x00084C22u, 0x000D1826u); /* 0x0D180E-0x0D1830 */
        } else {
            draw_tile(m, r, a5, 0x00084C1Eu, 0x000D184Eu); /* 0x0D1836-0x0D1858 */
            wr32(m, a5 + 0x6F10u, rd32(m, a5 + 0x6F10u) + 4u); /* 0x0D185C */
        }
    }
    r->a[7] += 4u;                             /* 0x0D1864 rts */
    return 0;
}
