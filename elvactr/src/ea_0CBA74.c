/* ROM 0x0CBA74: one-shot "exit sign / level-section" latch.  While the flag
 * byte A5+0x1C61 is clear and the 16.16 vertical scroll A5+0x1BAC has reached
 * 0x5E8 in its integer (high) word, set the flag and install the section's
 * artwork pointers at A5+0x984..+0x994, its four words at +0x998..+0x99E and
 * the level-script record 0x000CD138 at A5+0x1C7E.  Otherwise it returns at
 * once and leaves memory alone.
 *
 *   0CBA74  tst.b $1c61(a5) ; bne 0CBACE
 *   0CBA7A  cmpi.w #$5e8,$1bac(a5) ; blt 0CBACE
 *   0CBA82  st.b $1c61(a5)                        (0xFF)
 *   0CBA86  move.l #$1279D4,$984(a5)
 *   0CBA8E  move.l #$127BD6,$988(a5)
 *   0CBA96  move.l #$127DDA,$98C(a5)
 *   0CBA9E  move.l #$128178,$990(a5)
 *   0CBAA6  move.w #$0000,$998(a5)
 *   0CBAAC  move.w #$0380,$99A(a5)
 *   0CBAB2  move.w #$00D8,$99C(a5)
 *   0CBAB8  move.w #$01A8,$99E(a5)
 *   0CBABE  move.l #$1295D8,$994(a5)
 *   0CBAC6  move.l #$000CD138,$1C7E(a5)
 *   0CBACE  rts
 *
 * No register (data or address) is touched; only those Work RAM fields change. */
#include "ea_auto.h"

int Ea_0CBA74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C61u) != 0u) {              /* 0x0CBA74 tst.b ; bne 0x0CBACE */
        r->a[7] += 4u;                             /* 0x0CBACE rts */
        return 0;
    }
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x05E8) { /* 0x0CBA7A cmpi.w ; blt 0x0CBACE */
        r->a[7] += 4u;                             /* 0x0CBACE rts */
        return 0;
    }

    wr8(m, a5 + 0x1C61u, 0xFFu);                   /* 0x0CBA82 st.b (Scc) */
    wr32(m, a5 + 0x0984u, 0x001279D4u);            /* 0x0CBA86 */
    wr32(m, a5 + 0x0988u, 0x00127BD6u);            /* 0x0CBA8E */
    wr32(m, a5 + 0x098Cu, 0x00127DDAu);            /* 0x0CBA96 */
    wr32(m, a5 + 0x0990u, 0x00128178u);            /* 0x0CBA9E */
    wr16(m, a5 + 0x0998u, 0x0000u);                /* 0x0CBAA6 */
    wr16(m, a5 + 0x099Au, 0x0380u);                /* 0x0CBAAC */
    wr16(m, a5 + 0x099Cu, 0x00D8u);                /* 0x0CBAB2 */
    wr16(m, a5 + 0x099Eu, 0x01A8u);                /* 0x0CBAB8 */
    wr32(m, a5 + 0x0994u, 0x001295D8u);            /* 0x0CBABE */
    wr32(m, a5 + 0x1C7Eu, 0x000CD138u);            /* 0x0CBAC6 */
    r->a[7] += 4u;                                 /* 0x0CBACE rts */
    return 0;
}
