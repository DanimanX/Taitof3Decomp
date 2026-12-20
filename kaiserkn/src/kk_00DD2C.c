/* ROM 0x00DD2C: initialize knockback/launch velocity and timer fields on fighter A2, clear bit 7 of A2+0x03, and yield 1 frame via jsr $A86 when A5+0x3C25 is non-zero. */
#include "kk_auto.h"

int Kk_00DD2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    wr32(m, a2 + 0x08u, 0x00010000u);                              /* 0x00DD2C move.l #$10000, $8(a2) */
    wr32(m, a2 + 0x34u, 0x00020000u);                              /* 0x00DD34 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00DD3C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x00028000u);                              /* 0x00DD40 move.l #$28000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x00DD48 move.l #$ffffc000, $40(a2) */

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x80u));    /* 0x00DD50..0x00DD88 bra.b $dd88 ; bclr.b #$7, $3(a2) */
    if (rd8(m, a5 + 0x3C25u) != 0u) {                              /* 0x00DD8E..0x00DD92 tst.b $3c25(a5) ; beq.b $dd9e */
        push_word(m, r, 0x0001u);                                  /* 0x00DD94 move.w #$1, -(a7) */
        push_long(m, r, 0x0000DD9Cu);                              /* 0x00DD98 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }

    /* 0x00DD9E..0x00DE16 (no capture reaches it yet, not counted) */
    return -1;
}
