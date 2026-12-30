/* ROM 0x004F34: format packed BCD bytes at A1-1 (count D2+1) into A6-0x22, then tail-branch to 0x00504E. */
#include "pb_auto.h"

int Pb_004F34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1] - 1u;                     /* 0x004F34 subq.l #$1, a1 */
    uint32_t a0 = r->a[6] - 0x22u;                  /* 0x004F36 lea.l -$22(a6), a0 */
    uint32_t d0 = a0;                               /* 0x004F3A move.l a0, d0 */
    uint8_t d1b = (uint8_t)((uint8_t)r->d[1] >> 4); /* 0x004F3C lsr.b #$4, d1 */
    uint16_t d2w = (uint16_t)r->d[2];
    int skip_first_hi = (d1b == 0u);                /* 0x004F3E beq.b $4f4a */

    for (;;) {
        if (!skip_first_hi) {
            d1b = (uint8_t)(rd8(m, a1) >> 4);       /* 0x004F40..0x004F42 move.b (a1), d1 ; lsr.b #4, d1 */
            d1b = (uint8_t)(d1b + 0x30u);           /* 0x004F44 addi.b #$30, d1 */
            wr8(m, a0++, d1b);                      /* 0x004F48 move.b d1, (a0)+ */
        }
        skip_first_hi = 0;
        d1b = (uint8_t)(rd8(m, a1++) & 0x0Fu);      /* 0x004F4A..0x004F4C move.b (a1)+, d1 ; andi.b #$f, d1 */
        d1b = (uint8_t)(d1b + 0x30u);               /* 0x004F50 addi.b #$30, d1 */
        wr8(m, a0++, d1b);                          /* 0x004F54 move.b d1, (a0)+ */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x004F56 dbra d2, $4f40 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    {
        uint32_t end_a0 = a0;
        a0 = d0;                                    /* 0x004F5A exg.l d0, a0 */
        d0 = end_a0 - a0;                           /* 0x004F5C sub.l a0, d0 */
    }
    r->d[0] = d0;
    r->d[1] = 0u;                                   /* 0x004F5E moveq #$0, d1 */
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = a0;
    r->a[1] = a1;
    return Pb_00504E(m, r);                         /* 0x004F60 bra.w $504e */
}
