/* ROM 0x0B1408: scan 0x41F788+1 stride-0x10 slots from A4; convert active+bit1 slots to bit5, clear +6/+7, and count them in A0+0x1F. */
#include "pb_auto.h"

int Pb_0B1408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[4];                          /* 0x0B1408 movea.l a4, a1 */
    uint16_t d0 = rd16(m, 0x0041F788u);             /* 0x0B140A move.w $41f788.l, d0 */

    wr8(m, a0 + 0x1Fu, 0u);                         /* 0x0B1410 clr.b $1f(a0) */

    for (;;) {
        uint8_t b = rd8(m, a1);
        if ((b & 0x80u) != 0u && (b & 0x02u) != 0u) { /* 0x0B1414..0x0B141E btst #7,(a1) ; beq ; btst #1,(a1) ; beq */
            b = (uint8_t)((b | 0x20u) & ~0x02u);    /* 0x0B1420..0x0B1424 bset #5,(a1) ; bclr #1,(a1) */
            wr8(m, a1, b);
            wr8(m, a1 + 6u, 0u);                    /* 0x0B1428 clr.b $6(a1) */
            wr8(m, a1 + 7u, 0u);                    /* 0x0B142C clr.b $7(a1) */
            wr8(m, a0 + 0x1Fu, (uint8_t)(rd8(m, a0 + 0x1Fu) + 1u)); /* 0x0B1430 addi.b #$1, $1f(a0) */
        }
        a1 += 0x10u;                                /* 0x0B1436 adda.l #$10, a1 */
        if (d0 == 0u) {                             /* 0x0B143C dbra d0, $b1414 */
            d0 = 0xFFFFu;
            break;
        }
        d0--;
    }

    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                  /* 0x0B1440 rts */
    return 0;
}
