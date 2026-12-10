/* ROM 0x092252: walk 12 16-byte slots starting at A4+0x80; for each slot whose
 * word count is positive, call the 0x02D784 helper and clamp the slot's word
 * count to -1 when the returned X/Y (biased by 0x80/0xB0) fall outside the
 * screen box.  DBRA decrements only the LOW word of D7 and stops at $FFFF, so
 * D7 ends as 0x0000FFFF and A3 ends 12*$10 past A4+0x80. */
#include "gl_auto.h"

int Gl_092252(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x80u;      /* 0x092252 lea.l $80(a4),a3 */
    uint32_t d7 = 0x0000000Bu;          /* 0x092256 move.w #$b,d7 (move.w clears the upper word) */
    int16_t  w;
    uint32_t x, y;

    for (;;) {
        /* 0x09225A tst.w (a3) ; 0x09225C ble.b $92290 (signed) */
        w = (int16_t)rd16(m, a3);
        if (w > 0) {
            r->a[0] = 0x000C445Cu;      /* 0x09225E lea.l $c445c.l,a0 */

            r->d[0] = rd32(m, a3 + 4u); /* 0x092264 movem.l $4(a3),d0-d2 */
            r->d[1] = rd32(m, a3 + 8u);
            r->d[2] = rd32(m, a3 + 12u);

            r->d[3] = 0x0000001Cu;      /* 0x09226A move.w #$1c,d3 */
            r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 2u); /* 0x09226E move.w $2(a3),d5 */

            push_long(m, r, 0x00092278u); /* 0x092272 jsr $2d784.l */
            Gl_02D784(m, r);

            /* 0x092278 addi.w #$80,d0 : low word only */
            x = (r->d[0] + 0x0080u) & 0xFFFFu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | x;

            /* 0x09227C cmpi.w #$100,d0 ; 0x092280 bhi.b $9228C (unsigned) */
            if (x > 0x0100u) {
                wr16(m, a3, 0xFFFFu);   /* 0x09228C move.w #$ffff,(a3) */
            } else {
                /* 0x092282 addi.w #$b0,d1 : low word only */
                y = (r->d[1] + 0x00B0u) & 0xFFFFu;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
                /* 0x092286 cmpi.w #$160,d1 ; 0x09228A bls.b $92290 (unsigned) */
                if (y > 0x0160u) {
                    wr16(m, a3, 0xFFFFu); /* 0x09228C */
                }
            }
        }

        a3 += 0x10u;                    /* 0x092290 adda.w #$10,a3 */

        /* 0x092294 dbra d7,$9225A : only the low word is decremented, the
         * upper word keeps the 0x0000 that move.w #$b left there, and the
         * branch is taken while the low word is not $FFFF. */
        d7 = (d7 & 0xFFFF0000u) | ((d7 - 1u) & 0xFFFFu);
        if ((d7 & 0xFFFFu) != 0xFFFFu) continue;
        break;
    }

    r->a[3] = a3;                       /* 0x092294 leaves A3 past the last slot */
    r->d[7] = d7;                       /* DBRA leaves D7 = 0x0000FFFF */
    r->a[7] = r->a[7] + 4u;             /* 0x092298 rts */
    return 0;
}
