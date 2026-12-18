/* ROM 0x00765C: trigger object turn-around state (0x005A = 9 or 10) when facing away from target (a2+0x6C). */
#include "kk_auto.h"

int Kk_00765C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d0_w;
    uint16_t d1_w;

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x007660 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    a1 = rd32(m, a2 + 0x6Cu);                                      /* 0x007664 movea.l $6c(a2),a1 */
    d0_w = rd16(m, a2 + 4u);                                       /* 0x007668 move.w $4(a2),d0 */
    d1_w = rd16(m, a1 + 4u);                                       /* 0x00766C move.w $4(a1),d1 */

    if (rd16(m, a1 + 0x1Au) == 0u                                  /* 0x007670 tst.w ([$6c,a2],$1a) ; 0x007678 bne.b $76a8 */
        && (rd8(m, a1) & 0x80u) != 0u                              /* 0x00767A btst.b #$7,([$6c,a2]) ; 0x007684 beq.b $76a8 */
        && rd16(m, a2 + 0x5Au) != 8u) {                            /* 0x007686 cmpi.w #$8,$5a(a2) ; 0x00768C beq.b $76a8 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x007696 (no capture reaches it yet, not counted) */
            d0_w = (uint16_t)(d0_w + rd16(m, a2 + 0x1Cu));
            d1_w = (uint16_t)(d1_w - rd16(m, a1 + 0x1Cu));
        } else {                                                   /* 0x0076A0 (no capture reaches it yet, not counted) */
            d0_w = (uint16_t)(d0_w - rd16(m, a2 + 0x1Cu));
            d1_w = (uint16_t)(d1_w + rd16(m, a1 + 0x1Cu));
        }
    }

    d0_w = (uint16_t)(d0_w - d1_w);                                /* 0x0076A8 sub.w d1,d0 */
    if (d0_w != 0u) {                                              /* 0x0076AA beq.b $76ee */
        d0_w &= 0x8000u;                                           /* 0x0076AC andi.w #$8000,d0 */
        d0_w >>= 7;                                                /* 0x0076B0 lsr.w #$7,d0 */
        d1_w = rd16(m, a2 + 0x0Cu) & 0x0100u;                      /* 0x0076B2..0x0076B6 move.w $c(a2),d1 ; andi.w #$100,d1 */
        if (d0_w == d1_w) {                                        /* 0x0076BA cmp.w d1,d0 ; 0x0076BC bne.b $76ee */
            uint16_t st = rd16(m, a2 + 0x58u);                     /* 0x0076BE..0x0076C4 tst.w $58(a2) ; cmpi.w #$3,$58(a2) */

            if (st == 3u) {
                wr16(m, a2 + 0x5Au, 0x000Au);                      /* 0x0076CC move.w #$a,$5a(a2) */
            } else {
                wr16(m, a2 + 0x5Au, 0x0009u);                      /* 0x0076DE move.w #$9,$5a(a2) */
            }
            wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x08u));             /* 0x0076D2 / 0x0076E4 bset.b #$3,$0(a2) */
            wr16(m, a2 + 0x96u, 0u);                               /* 0x0076D8 / 0x0076EA clr.w $96(a2) */
        }
    }

    r->a[1] = a1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    r->a[7] += 4u;                                                 /* 0x0076EE rts */
    return 0;
}
