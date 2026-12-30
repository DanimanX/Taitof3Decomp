/* ROM 0x0B1DB6: mark matching active bubbles (type == D0.b) in grid A4 and set 0x41F844 bit 4. */
#include "pb_auto.h"

int Pb_0B1DB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 28u;
    uint32_t a1 = r->a[4];                          /* 0x0B1DBA movea.l a4, a1 */
    uint32_t d1 = set_word(r->d[1], rd16(m, 0x0041F788u)); /* 0x0B1DBC move.w $41f788.l, d1 */
    uint8_t d0b = (uint8_t)r->d[0];
    uint16_t d1w;

    r->a[7] = save_sp;                              /* 0x0B1DB6 movem.l d0-d1/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);
    wr32(m, save_sp + 24u, r->a[4]);

    for (;;) {
        wr32(m, save_sp - 4u, d1);                  /* 0x0B1DC2 movem.l d1, -(a7) */
        if ((rd8(m, a1) & 0x80u) != 0u) {           /* 0x0B1DC6..0x0B1DCA btst.b #7,(a1) ; beq.w $b1de2 */
            if (rd8(m, a1 + 2u) == d0b) {           /* 0x0B1DCE..0x0B1DD2 cmp.b $2(a1),d0 ; bne.b $b1de2 */
                wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x01u)); /* 0x0B1DD4 bset.b #0,$1(a1) */
                wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x10u)); /* 0x0B1DDA bset.b #4,$41f844.l */
            }
        }
        d1 = rd32(m, save_sp - 4u);                 /* 0x0B1DE2 movem.l (a7)+, d1 */
        a1 += 0x10u;                                /* 0x0B1DE6 adda.l #$10, a1 */
        d1w = (uint16_t)((uint16_t)d1 - 1u);        /* 0x0B1DEC dbra d1, $b1dc2 */
        d1 = set_word(d1, d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B1DF0 movem.l (a7)+, d0-d1/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[4] = rd32(m, save_sp + 24u);
    r->a[7] = save_sp + 28u + 4u;                   /* 0x0B1DF4 rts */
    return 0;
}
