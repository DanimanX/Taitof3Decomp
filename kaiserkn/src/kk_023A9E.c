/* ROM 0x023A9E: companion/object task 0x1D initialization (loads parent fighter, initializes fields, yields) */
#include "kk_auto.h"

int Kk_023A9E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    switch (r->pc) {
    case 0x023A9Eu: goto L_023A9E;
    default: return -1;
    }

L_023A9E:
    /* 0x023A9E movea.l (a7)+, a2 */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x023AA0 move.w #$1d, $14(a2) */
    wr16(m, r->a[2] + 0x14u, 0x001Du);
    /* 0x023AA6 clr.b $1(a2) */
    wr8(m, r->a[2] + 0x01u, 0u);
    /* 0x023AAA movea.l $2c(a2), a3 */
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);
    /* 0x023AAE move.w $14(a3), d0 */
    d0w = rd16(m, r->a[3] + 0x14u);
    /* 0x023AB2 subq.w #$6, d0 */
    d0w = (uint16_t)(d0w - 6u);
    /* 0x023AB4 add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);
    /* 0x023AB6 addi.w #$1c, d0 */
    d0w = (uint16_t)(d0w + 0x1Cu);
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x023ABA move.w d0, $12(a2) */
    wr16(m, r->a[2] + 0x12u, d0w);
    /* 0x023ABE move.w #$241, $16(a2) */
    wr16(m, r->a[2] + 0x16u, 0x0241u);
    /* 0x023AC4 clr.w $58(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);
    /* 0x023AC8 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);
    /* 0x023ACC sf.b $66(a2) */
    wr8(m, r->a[2] + 0x66u, 0u);
    /* 0x023AD0 clr.l $4c(a2) */
    wr32(m, r->a[2] + 0x4Cu, 0u);
    /* 0x023AD4 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x023AD8 jsr $a86.w */
    push_long(m, r, 0x00023ADCu);
    r->pc = 0x000A86u;
    return 0;
}
