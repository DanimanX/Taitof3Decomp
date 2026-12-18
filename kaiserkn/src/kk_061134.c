/* ROM 0x061134: step scroll/camera offset at A5-0x7ED4 and A5+0x67BA when bit 4 of A5+0x67C2 is set. */
#include "kk_auto.h"

int Kk_061134(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 + 0x67C2u);                          /* 0x061134 btst.b #$4,$67c2(a5) */

    if ((flags & 0x10u) != 0u) {                                   /* 0x06113A beq.b $6115c */
        uint16_t off = rd16(m, a5 - 0x7ED4u);                      /* 0x06113C move.w -$7ed4(a5),d1 */
        uint32_t d1 = set_word(r->d[1], off);

        if ((int16_t)off <= (int16_t)0xFFE0u) {                    /* 0x061140..0x061146 cmpi.w #$ffe0,-$7ed4(a5) ; ble.w $61164 */
            r->d[1] = set_word(d1, 0xFFFFu);                       /* 0x061164 move.w #$ffff,d1 */
            r->a[7] += 4u;                                         /* 0x061168 rts */
            return 0;
        }
        d1 -= 0x00010000u;                                         /* 0x06114A subi.l #$10000,d1 */
        r->d[1] = d1;
        wr32(m, a5 - 0x7ED4u, d1);                                 /* 0x061150 move.l d1,-$7ed4(a5) */
        wr32(m, a5 + 0x67BAu, rd32(m, a5 + 0x67BAu) + 0x00010000u); /* 0x061154 addi.l #$10000,$67ba(a5) */
    }
    wr8(m, a5 + 0x67C2u, (uint8_t)(flags ^ 0x10u));                /* 0x06115C bchg.b #$4,$67c2(a5) */
    r->a[7] += 4u;                                                 /* 0x061162 rts */
    return 0;
}
