/* ROM 0x04D35A: particle step callback; add D0 to D2 and 0xFF8 to D4.W, killing the slot via 0x04D2D4 into the 0x04D264 loop on carry. */
#include "kk_auto.h"

int Kk_04D35A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sum;
    uint16_t d7w;

    r->d[2] += r->d[0];                                            /* 0x04D35A add.l d0,d2 */
    sum = (uint32_t)(uint16_t)r->d[4] + 0x0FF8u;                   /* 0x04D35C addi.w #$ff8,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)sum);
    if (sum <= 0xFFFFu) {                                          /* 0x04D360 bcs.w $4d2d4 */
        r->a[7] += 4u;                                             /* 0x04D364 rts */
        return 0;
    }

    r->a[7] += 4u;                                                 /* 0x04D2D4 addq.l #$4,a7 */
    wr16(m, r->a[6], 0xFFFFu);                                     /* 0x04D2D6 move.w #$ffff,(a6) */
    r->a[6] += 0x40u;                                              /* 0x04D2DA..0x04D29E bra.b $4d29e ; lea.l $40(a6),a6 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x04D2A2 dbra d7,$4d264 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        /* 0x04D264 (no capture reaches it yet, not counted) */
        return Kk_04D264(m, r);
    }
    r->a[7] += 4u;                                                 /* 0x04D2A6 rts */
    return 0;
}
