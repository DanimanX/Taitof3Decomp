/* ROM 0x000516: continuation of the "wait" state after the 0x18-frame Line-A
 * pause at 0x0004F6: clear the busy byte A5-0x32B7, and unless a demo/menu
 * override (A5-0x7E62, A5+0x21C, A5-0x326B=2) is active, arm A5-0x32B4 with
 * sound 0xB0 and start it; finally mark A5-0x32B7 = 2. */
#include "bb_auto.h"

int Bb_000516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int quiet;

    r->a[7] += 2u;                              /* 0x000516 addq.l #2,a7 */
    wr8(m, a5 - 0x32B7u, 0u);                   /* 0x000518 clr.b -0x32b7(a5) */

    /* 0x00051C tst.b -0x7e62(a5) ; bne.b $53e */
    quiet = rd8(m, a5 - 0x7E62u) != 0u;
    /* 0x000522 tst.b $21c(a5) ; beq.b $53e */
    if (!quiet && rd8(m, a5 + 0x21Cu) == 0u)
        quiet = 1;
    /* 0x000528 cmpi.b #$2,-0x326b(a5) ; beq.b $53e */
    if (!quiet && rd8(m, a5 - 0x326Bu) == 2u)
        quiet = 1;

    if (quiet) {
        wr16(m, a5 - 0x32B4u, 0x00B0u);         /* 0x00053E move.w #$b0,-0x32b4(a5) */
        push_word(m, r, 0x00B0u);               /* 0x000544 move.w #$b0,-(a7) */
        push_long(m, r, 0x00054Eu);             /* 0x000548 jsr $f42e6.l */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x00054E addq.l #2,a7 */
    } else {
        /* 0x000530 move.w #$b0,-(a7) ; 0x000534 cmpi.w #$8b,(a7) never
         * matches ; 0x000538 adda.w #$2,a7 ; 0x00053C bne.b $550 */
        push_word(m, r, 0x00B0u);
        r->a[7] += 2u;
    }

    wr8(m, a5 - 0x32B7u, 2u);                   /* 0x000550 move.b #$2,-0x32b7(a5) */
    return 0;                                   /* captured exit 0x000556 */
}
