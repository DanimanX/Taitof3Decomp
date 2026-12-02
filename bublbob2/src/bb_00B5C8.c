/* ROM 0x00B5C8: update per-player invulnerability/respawn timer (+0x29A) and
 * flag (+0x282) for players 0 and 1 when active (state 2) on non-final rounds. */
#include "bb_auto.h"

int Bb_00B5C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = a5 - 0x36B8u;                 /* 0x00B5C8 lea -$36b8(a5),a6 */
    uint16_t d7 = 1u;                           /* 0x00B5CC moveq #1,d7 */
    uint32_t d6 = 0u;                           /* 0x00B5CE moveq #0,d6 */
    uint16_t d0 = 0u;

    for (;;) {
        uint32_t p = (uint32_t)(int32_t)(int16_t)(uint16_t)d6;

        d0 = rd16(m, a5 + 0x1E2u);              /* 0x00B5D0 move.w $1e2(a5),d0 */
        if (d0 == rd16(m, a5 + 0x0F8u) ||       /* 0x00B5D4-0x00B5D8 cmp.w $f8(a5),d0 ; beq */
            rd8(m, a5 + 0x203u) != 0u) {        /* 0x00B5DA-0x00B5DE tst.b $203(a5) ; bne */
            wr8(m, a5 + 0x282u + p, 0u);        /* 0x00B5F2 move.b #0,$282(a5,d6.w) */
        } else if (rd8(m, a5 - 0x3280u + p) == 2u) { /* 0x00B5E0-0x00B5E8 cmpi.b #2,-$3280(a5,d6.w) ; bne */
            uint8_t t = rd8(m, a5 + 0x29Au + p); /* 0x00B5EA-0x00B5F0 tst.b $29a(a5,d6.w) */

            if (t == 0u) {
                wr8(m, a5 + 0x282u + p, 0u);    /* 0x00B5F2 move.b #0,$282(a5,d6.w) */
            } else {
                wr8(m, a5 + 0x29Au + p, (uint8_t)(t - 1u)); /* 0x00B5FC subq.b #1,$29a(a5,d6.w) */
                wr8(m, a5 + 0x282u + p, 0x10u); /* 0x00B602 move.b #$10,$282(a5,d6.w) */
            }
        }
        d6++;                                   /* 0x00B60A addq.l #1,d6 */
        a6 += 0x80u;                            /* 0x00B60C adda.w #$80,a6 */
        if (d7-- == 0u)                         /* 0x00B610 dbra d7,$b5d0 */
            break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[6] = d6;
    r->d[7] = 0x0000FFFFu;
    r->a[6] = a6;
    r->a[7] += 4u;                              /* 0x00B614 rts */
    return 0;
}
