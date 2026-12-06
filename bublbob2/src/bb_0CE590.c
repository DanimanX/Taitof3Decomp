/* ROM 0x0CE590: switch boss phase byte A5+0x6EFC to 2, clear bit 2 of (A6),
 * set bit 7 of A6+1, and when A5+0x6EFF >= 6 run the defeat/sparkle helper
 * 0x0CED14.
 * Fixed: 0x0CED14 pushes the sound-probe word 0x79 on the path that skips 0x0CED4C.
 */
#include "bb_auto.h"

/* ROM 0x0CED14: spawn a sparkle (0x0AFC24), play sound 0x79 (0x0F42E6) unless
 * muted, and clear the long at (A6). */
static void h_0CED14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    r->a[7] -= 2u; wr16(m, r->a[7], 0x0103u);   /* 0x0CED14 move.w #$103,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x00A0u);   /* 0x0CED18 move.w #$a0,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0000u);   /* 0x0CED1C move.w #$0,-(a7) */
    push_long(m, r, 0x000CED26u);               /* 0x0CED20 jsr $afc24.l */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                              /* 0x0CED26 adda.w #$6,a7 */

    if (rd8(m, a5 - 0x7E62u) != 0u ||           /* 0x0CED2A tst.b -$7e62(a5) */
        rd8(m, a5 + 0x021Cu) == 0u ||           /* 0x0CED30 tst.b $21c(a5) */
        rd8(m, a5 - 0x326Bu) == 2u) {           /* 0x0CED36 cmpi.b #$2,-$326b(a5) */
        wr16(m, a5 - 0x32B4u, 0x0079u);         /* 0x0CED4C move.w #$79,-$32b4(a5) */
        r->a[7] -= 2u; wr16(m, r->a[7], 0x0079u); /* 0x0CED52 move.w #$79,-(a7) */
        push_long(m, r, 0x000CED5Cu);           /* 0x0CED56 jsr $f42e6.l */
        Bb_0F42E6(m, r);
        r->a[7] += 2u;                          /* 0x0CED5C addq.l #$2,a7 */
    } else {
        r->a[7] -= 2u; wr16(m, r->a[7], 0x0079u); /* 0x0CED3E move.w #$79,-(a7) */
        r->a[7] += 2u;                          /* 0x0CED42-0x0CED4A cmpi.w #$8b,(a7) ; adda.w #$2,a7 ; bne 0x0CED5E */
    }
    wr32(m, a6, 0u);                            /* 0x0CED5E clr.l (a6) */
    r->a[7] += 4u;                              /* 0x0CED60 rts */
}

int Bb_0CE590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a5 + 0x6EFCu, 2u);                   /* 0x0CE590 move.b #$2,$6efc(a5) */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u)); /* 0x0CE596 bclr.b #$2,(a6) */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CE59A bset.b #$7,$1(a6) */
    if ((int8_t)rd8(m, a5 + 0x6EFFu) >= 6) {    /* 0x0CE5A0 cmpi.b #$6,$6eff(a5) ; blt */
        push_long(m, r, 0x000CE5ACu);           /* 0x0CE5A8 bsr.w $ced14 */
        h_0CED14(m, r);
    }
    r->a[7] += 4u;                              /* 0x0CE5AC rts */
    return 0;
}
