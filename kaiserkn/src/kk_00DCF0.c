/* ROM 0x00DCF0: initialize knockback/launch velocity fields on fighter A2, branch to 0x00DD88 to clear bit 7 of A2+0x03, and yield 1 frame via jsr $A86 when A5+0x3C25 is non-zero. */
#include "kk_auto.h"

int Kk_00DCF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    wr32(m, a2 + 0x34u, 0x00020000u);                              /* 0x00DCF0 move.l #$20000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00DCF8 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x00018000u);                              /* 0x00DCFC move.l #$18000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x00DD04 move.l #$ffffc000, $40(a2) */

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x80u));    /* 0x00DD0C bra.b $dd88 ; 0x00DD88 bclr.b #$7, $3(a2) */
    if (rd8(m, a5 + 0x3C25u) != 0u) {                              /* 0x00DD8E..0x00DD92 tst.b $3c25(a5) ; beq.b $dd9e */
        push_word(m, r, 0x0001u);                                  /* 0x00DD94 move.w #$1, -(a7) */
        push_long(m, r, 0x0000DD9Cu);                              /* 0x00DD98 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }

    r->pc = 0x00DD9Eu;                                             /* the common tail of the launches, in 0x00DD2C */
    return 0;
}
