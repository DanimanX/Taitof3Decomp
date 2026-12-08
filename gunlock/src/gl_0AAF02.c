/* ROM 0x0AAF02: advance the wrap-around index at A4+0x14, recompute the base
 * A4+0x08/+0x0C/+0x10 from A5-0x2968.. with Gl_0AAF90, then re-centre the eight
 * 3-word sprite blocks at A4+0x60 (each coordinate that is more than 0x400 away
 * from the base is shifted by +/-0x800), and finally queue the 0x900 object whose
 * per-frame pointer is 0x0AAFC2 through 0x02941E. */
#include "gl_auto.h"

int Gl_0AAF02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0, a1;
    uint16_t d0w;
    int k;

    /* 0x0AAF02 move.b $14(a4),d0 ; 0x0AAF06 addq.b #$1,d0 ; 0x0AAF08 andi.b #$7,d0 */
    d0w = (uint16_t)((rd8(m, a4 + 0x0014u) + 1u) & 0x07u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
    /* 0x0AAF0C move.b d0,$14(a4) */
    wr8(m, a4 + 0x0014u, (uint8_t)d0w);
    /* 0x0AAF10 jsr $aaf90(pc) */
    push_long(m, r, 0x0AAF14u);
    Gl_0AAF90(m, r);

    /* 0x0AAF14 moveq #$7,d7 ; 0x0AAF16 lea.l $60(a4),a0 ; 0x0AAF1A lea.l $a0(a4),a1 */
    r->d[7] = 0x00000007u;
    a0 = a4 + 0x0060u;
    a1 = a4 + 0x00A0u;

    for (k = 0; k < 8; k++) {
        int axis;

        for (axis = 0; axis < 3; axis++) {
            uint32_t base = a4 + 0x0008u + (uint32_t)axis * 4u;

            d0w = rd16(m, a0);                     /* 0x0AAF1E/3E/5E move.w (a0)+,d0 */
            a0 += 2u;
            d0w = (uint16_t)(d0w - rd16(m, base)); /* sub.w $8/$c/$10(a4),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            if ((int16_t)d0w < (int16_t)0xFC00) {
                /* 0x0AAF24 cmpi.w #$fc00,d0 ; 0x0AAF28 blt.b $aaf38 */
                wr16(m, a0 - 2u, (uint16_t)(rd16(m, a0 - 2u) + 0x0800u));
            } else if ((int16_t)d0w > 0x0400) {
                /* 0x0AAF2A cmpi.w #$400,d0 ; 0x0AAF2E ble.b $aaf3e */
                wr16(m, a0 - 2u, (uint16_t)(rd16(m, a0 - 2u) - 0x0800u));
            }
        }
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;    /* dbra d7 leaves 0xFFFF */
    r->a[0] = a0;
    r->a[1] = a1;

    /* 0x0AAF82 move.w #$900,d0 ; 0x0AAF86 lea.l $aafc2(pc),a0 ; 0x0AAF8A jmp $2941e.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0900u;
    r->a[0] = 0x000AAFC2u;
    return Gl_02941E(m, r);                        /* tail jmp: its rts pops our return address */
}
