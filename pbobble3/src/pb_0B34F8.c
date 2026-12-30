/* ROM 0x0B34F8: pick next bubble color from active mask 0x41CDB8 (or fallback A0+0x18), update A0+0x11/+0x18/+0xCE and color histogram 0x41CDC8 (stops at 0x0B3578). */
#include "pb_auto.h"

int Pb_0B34F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a3 = 0x0041CDB8u;                      /* 0x0B34F8 lea.l $41cdb8.l, a3 */
    uint8_t d0b;
    uint32_t sp_save;

    if (rd32(m, a3) == 0u && rd32(m, a3 + 4u) == 0u) { /* 0x0B34FE..0x0B3506 */
        d0b = rd8(m, a0 + 0x18u);                   /* 0x0B3508 move.b $18(a0), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else {
        uint16_t d1w = 7u;                          /* 0x0B3510 move.w #$7, d1 */
        d0b = 0u;                                   /* 0x0B350E clr.b d0 */
        do {                                        /* 0x0B351A..0x0B3522 */
            if (rd8(m, a3) != 0u) {
                d0b = (uint8_t)(d0b + 1u);          /* 0x0B351E addi.b #$1, d0 */
            }
            a3 += 1u;
            d1w = (uint16_t)(d1w - 1u);
        } while (d1w != 0xFFFFu);
        r->d[1] = set_word(r->d[1], 0xFFFFu);
        wr8(m, a0 + 0x1Cu, d0b);                    /* 0x0B3526 move.b d0, $1c(a0) */

        push_long(m, r, 0x000B3530u);               /* 0x0B352A jsr $b4c5a.l */
        if (Pb_0B4C5A(m, r) < 0) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3530 andi.w #$7, d0 */
        a3 = 0x0041CDB8u;                           /* 0x0B3534 lea.l $41cdb8.l, a3 */
        while (rd8(m, a3 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]) == 0u) { /* 0x0B353A..0x0B353E */
            push_long(m, r, 0x000B3546u);           /* 0x0B3540 jsr $b4c5a.l */
            if (Pb_0B4C5A(m, r) < 0) {
                return -1;
            }
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3546 andi.w #$7, d0 */
        }
        d0b = (uint8_t)((uint8_t)r->d[0] + 1u);     /* 0x0B354C addi.b #$1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    }

    r->a[3] = a3;
    wr8(m, a0 + 0x11u, d0b);                        /* 0x0B3550 move.b d0, $11(a0) */
    wr8(m, a0 + 0x18u, d0b);                        /* 0x0B3554 move.b d0, $18(a0) */
    wr16(m, a0 + 0xCEu, (uint16_t)(rd16(m, a0 + 0xCEu) + 1u)); /* 0x0B3558 addi.w #$1, $ce(a0) */

    sp_save = r->a[7] - 8u;                         /* 0x0B355E movem.l d0/a1, -(a7) */
    wr32(m, sp_save + 0u, r->d[0]);
    wr32(m, sp_save + 4u, r->a[1]);
    {
        int16_t idx = (int16_t)(int8_t)(uint8_t)(d0b - 1u); /* 0x0B3568..0x0B356C */
        uint32_t addr = 0x0041CDC8u + (uint32_t)(int32_t)idx;
        wr8(m, addr, (uint8_t)(rd8(m, addr) + 1u)); /* 0x0B356E addi.b #$1, (a1, d0.w) */
    }
    /* 0x0B3574 movem.l (a7)+, d0/a1 restores d0 and a1 */
    /* Capture stops at 0x0B3578 (F3_EXIT=0B3578 F3_INJECT_ABORT=1), SP stays at entry_SP. */
    return 0;
}
