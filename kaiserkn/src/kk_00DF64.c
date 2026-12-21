/* ROM 0x00DF64: initialize knockback/launch velocity and timer fields on fighter A2, clear bit 7 of A2+0x03, and yield 1 frame via jsr $A86 when A5+0x3C25 is non-zero.
 * ROM 0x00DF82: Ghidra's separate entry for the displacement word ($40) of the move.l #$ffffc000,$40(a2) at 0x00DF7C inside this routine (covered by this translation). */
#include "kk_auto.h"

int Kk_00DF64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    wr32(m, a2 + 0x08u, 0x00010000u);                              /* 0x00DF64 move.l #$10000, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00DF6C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00DF70 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x00040000u);                              /* 0x00DF74 move.l #$40000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x00DF7C move.l #$ffffc000, $40(a2) */

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x80u));    /* 0x00DF84 bclr.b #$7, $3(a2) */
    if (rd8(m, a5 + 0x3C25u) != 0u) {                              /* 0x00DF8A..0x00DF8E tst.b $3c25(a5) ; beq.b $df9a */
        push_word(m, r, 0x0001u);                                  /* 0x00DF90 move.w #$1, -(a7) */
        push_long(m, r, 0x0000DF98u);                              /* 0x00DF94 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }

    /* 0x00DF9A.. (no capture reaches it yet, not counted) */
    return -1;
}
